#include "appender_impl.h"
#include<cerrno>
#include<iostream>
#include<stdexcept>
#include<system_error>
#include<utility>

#include"yukin/macros.h"

#if defined(_WIN32)
#include <io.h>
#else
#include <unistd.h>
#endif
//将formatter的记录打印到输出端
namespace yukin{
    Appender::Appender(std::unique_ptr<Impl> impl) noexcept:m_impl(std::move(impl)){}
    void Appender::setLevel(LogLevel::Level level) noexcept{
        m_impl -> setLevel(level);
    }
    LogLevel::Level Appender::getLevel() const noexcept{
        return m_impl ->getLevel();
    }
    void Appender::flush(){
        m_impl->flush();
    }
    void Appender::sync(){
        m_impl->sync();
    }

    void Appender::Impl::append(LogLevel::Level level,std::string_view formatted_record) noexcept{
        if(static_cast<u8>(level) < static_cast<u8>(getLevel())){
            return;
        }
        try
        {
            //这里lock_guard、mutex加锁会抛出异常
            std::lock_guard<std::mutex> lock(m_mutex);
            writeUnlocked(formatted_record);
            if(level == LogLevel::Level::LOG_LV_FATAL){
                flushUnlocked();
            }
        }
        catch(...)
        {
            constexpr std::string_view message= "yukin logger: appender operation failed\n";
            std::fwrite(message.data(),1,message.size(),stderr);
        }
        
    }

    void Appender::Impl::setLevel(LogLevel::Level level) noexcept{
        m_level.store(level,std::memory_order_release);
    }

    LogLevel::Level Appender::Impl::getLevel() const noexcept{
        return m_level.load(std::memory_order_acquire);
    }
    //数据从用户态缓冲区到内核缓冲区
    void Appender::Impl::flush(){
        std::lock_guard<std::mutex> lock(m_mutex);
        flushUnlocked();
    }
    //从内核态到真正的磁盘里面
    void Appender::Impl::sync(){
        std::lock_guard<std::mutex> lock(m_mutex);
        syncUnlocked();
    }

    class StdoutAppenderImpl final:public Appender::Impl{
        protected:
        void writeUnlocked(std::string_view formatted_record) noexcept override {
            std::cout.write(formatted_record.data(),static_cast<std::streamsize>(formatted_record.size()));
        }
        void flushUnlocked() noexcept override{
            std::cout.flush();
        }
        void syncUnlocked() noexcept override{
            flushUnlocked();
        }
    };

    class FileAppenderImpl final:public Appender::Impl{
        public:
        explicit FileAppenderImpl(const std::string& filename){
            if(filename.empty()){
                throw std::invalid_argument("logger file name cannot be empty");
            }
            m_file=std::fopen(filename.c_str(),"ab");
            if(m_file==nullptr){
                throw std::system_error(errno,std::generic_category(),"failed open logger file: "+ filename);
            }
        }
        ~FileAppenderImpl() override{
            if(m_file!=nullptr){
                std::fflush(m_file);
                std::fclose(m_file);
            }
        }
        protected:
        void writeUnlocked(std::string_view formatted_record) noexcept override{
            std::fwrite(formatted_record.data(),1,formatted_record.size(),m_file);
        }
        void flushUnlocked() noexcept override{
            std::fflush(m_file);
        }
        void syncUnlocked() noexcept override{
            #if defined(_WIN32)
                ::_commit(::_fileno(m_file));
            #else
                ::fdatasync(::fileno(m_file));
            #endif
        }
        private:
        std::FILE *m_file = nullptr;
    };
    AppenderPtr detail::AppenderAccess::MakeStdoutAppender(){
        return AppenderPtr(new Appender(std::make_unique<StdoutAppenderImpl>()));
    }
    AppenderPtr detail::AppenderAccess::MakeFileAppender(std::string filename){
        //私有构造函数配合工厂模式
        return AppenderPtr(new Appender(std::make_unique<FileAppenderImpl>(filename)));
    }
    void detail::AppenderAccess::Append(const AppenderPtr &appender,LogLevel::Level level,std::string_view formatted_record) noexcept{
        if(appender!=nullptr){
            appender->m_impl->append(level,formatted_record);
        }
    }

    AppenderPtr MakeStdoutAppender(){
        return detail::AppenderAccess::MakeStdoutAppender();
    }

    AppenderPtr MakeFileAppender(std::string filename){
        return detail::AppenderAccess::MakeFileAppender(std::move(filename));
    }
}   