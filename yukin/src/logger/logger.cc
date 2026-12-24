#include "logger_impl.h"

#include<algorithm>
#include<cstdio>
#include<mutex>
#include<stdexcept>
#include<unordered_map>
#include<utility>

#include"yukin/macros.h"
#include"appender_impl.h"
#include"buffer.h"

namespace yukin{
    constexpr std::string_view DEFAULT_LOG_PATTERN =
    "%d{%Y-%m-%d %H:%M:%S}.%u%Tthread-%t%Tfiber-%F%T[%p]%T%f:%l%T%m%n";
    Logger::Logger(std::string name):m_impl(std::make_unique<Impl>(std::move(name))){}
    Logger::~Logger()=default;

    bool Logger::shouldlog(LogLevel::Level level) const noexcept{
        return m_impl->shouldlog(level);
    }
    void Logger::setLevel(LogLevel::Level level) noexcept{
        m_impl->setLevel(level);
    }
    LogLevel::Level Logger::getLevel() const noexcept{
        return m_impl->getLevel();
    }
    std::string_view Logger::getName() const noexcept{
        return m_impl->getName();
    }
    void Logger::setFormatter(std::string_view pattern){
        auto formatter=std::make_shared<const detail::Formatter>(pattern);
        ASSERT_RETNONE2(formatter!=nullptr,"invalid logger format pattern");
        m_impl->setFormatter(std::move(formatter));
    }
    //注意对象什么时候有什么内容，指针使用还是需要判断是否是空
    std::string Logger::getFormatterPattern() const{
        auto formatter=m_impl->getFormatter();
        return formatter==nullptr? std::string():formatter->getPattern() ;
    }

    void Logger::addAppender(AppenderPtr Appender){
        m_impl->addAppender(std::move(Appender));
    }
    void Logger::removeAppender(const AppenderPtr& Appender){
        m_impl->removeAppender(Appender);
    }
    void Logger::clearAppenders(){
        m_impl->clearAppender();
    }

    void Logger::flush(){
        m_impl->flush();
    }
    void Logger::sync(){
        m_impl->sync();
    }

    Logger::Impl::Impl(std::string name):m_name(std::move(name)){
        if(name.empty())
            throw std::invalid_argument("logger name empty"); 
        m_formatter = std::make_shared<const detail::Formatter>(DEFAULT_LOG_PATTERN);       
    }
    bool Logger::Impl::shouldlog(LogLevel::Level level) const noexcept{
        if(static_cast<u8>(level)<static_cast<u8>(getLevel()))
            return false;
        {
            std::shared_lock<std::shared_mutex> lock(m_mutex);
            if(!m_appender.empty())
                return true;
        }
        
        return m_root!=nullptr&&m_root->shouldlog(level); 
    }        
    void Logger::Impl::submit(const detail::LogRecordView& record) noexcept{
        if(static_cast<u8>(record.m_level)<static_cast<u8>(getLevel())){
            return;
        }
        std::shared_lock<std::shared_mutex> lock(m_mutex);
        if(m_appender.empty()){
            lock.unlock();
            if(m_root!=nullptr){
                m_root->m_impl->submit(record);
            }
            return;
        }
        try{
            detail::FormattedRecordBuffer formatted_record;
            m_formatter->format(record,formatted_record);
            for(const AppenderPtr& appenderptr:m_appender){
                detail::AppenderAccess::Append(appenderptr,record.m_level,formatted_record.view());
            }
        }
        catch(...){
            constexpr std::string_view message="yukin logger:record formatting failed.\n";
            std::fwrite(message.data(),1,message.size(),stderr);
        }
    }
    void Logger::Impl::setLevel(LogLevel::Level level) noexcept{
        m_level.store(level,std::memory_order_release);
    }
    LogLevel::Level Logger::Impl::getLevel() const noexcept{
        return m_level.load(std::memory_order_acquire);
    }
    std::string_view Logger::Impl::getName() const noexcept{
        return m_name;
    }
    void Logger::Impl::setFormatter(std::shared_ptr<const detail::Formatter> formatter){
        ASSERT_RETNONE2(formatter!=nullptr,"logger formatter cont be null");
        std::unique_lock<std::shared_mutex> lock(m_mutex);
        m_formatter=std::move(formatter);
    }
    std::shared_ptr<const detail::Formatter> Logger::Impl::getFormatter() const noexcept{
        std::shared_lock<std::shared_mutex> lock(m_mutex);
        return m_formatter;
    }
    void Logger::Impl::addAppender(AppenderPtr appender){
        ASSERT_RETNONE2(appender!=nullptr,"logger appender connot be null");
        std::unique_lock<std::shared_mutex> lock(m_mutex);
        m_appender.push_back(std::move(appender));
    }
    void Logger::Impl::removeAppender(const AppenderPtr& appender){
        ASSERT_RETNONE2(appender!=nullptr,"logger appender connot be null");
        std::unique_lock<std::shared_mutex> lock(m_mutex);
        std::erase(m_appender,appender);
    }
    void Logger::Impl::clearAppender(){
        std::unique_lock<std::shared_mutex> lock(m_mutex);
        m_appender.clear();
    }

    void Logger::Impl::flush(){
        std::shared_lock<std::shared_mutex> lock(m_mutex);
        if(m_appender.empty()){
            lock.unlock();
            if(m_root!=nullptr){
                m_root->flush();
            }
            return;
        }
        for(const AppenderPtr& appender:m_appender){
            appender->flush();
        }
    }
    void Logger::Impl::sync(){
        std::shared_lock<std::shared_mutex> lock(m_mutex);
        if(m_appender.empty()){
            lock.unlock();
            if(m_root!=nullptr){
                m_root->sync();
            }
            return;
        }
        for(const AppenderPtr& appender:m_appender){
            appender->sync();
        }
    }
    void Logger::Impl::setRoot(LoggerPtr root) noexcept{
        m_root=root;
    }

    void detail::LoggerAccess::Submit(Logger& logger,const LogRecordView &record) noexcept{
        logger.m_impl->submit(record);
    }
    void detail::LoggerAccess::SetRoot(Logger& logger,LoggerPtr root) noexcept{
        logger.m_impl->setRoot(root);
    }
    //管理所有的logger
    class LoggerManager final
    {
        public: //管理所有的logger
            LoggerManager():m_root(std::make_shared<Logger>("root")){
                m_root->addAppender(MakeStdoutAppender());
                m_loggers.emplace("root",m_root);
            }

            [[nodiscard]] LoggerPtr getRoot() const noexcept{
                return m_root;
            }
            //返回指定的，没有就建立一个
            [[nodiscard]] LoggerPtr getLogger(std::string_view name){
                ASSERT_RETVAL2(!name.empty(),nullptr,"logger name cannot be empty");
                std::lock_guard<std::mutex> lock(m_mutex);
                const auto it=m_loggers.find(std::string(name));
                if(it!=m_loggers.end()){
                    return it->second;
                }
                auto logger = std::make_shared<Logger>(std::string(name));
                detail::LoggerAccess::SetRoot(*logger,m_root);
                m_loggers.emplace(name,logger);
                return logger;
            }
        private:
            mutable std::mutex m_mutex;
            std::unordered_map<std::string,LoggerPtr> m_loggers;
            LoggerPtr m_root;
    };
    
    LoggerManager& GetLoggerManager(){
        static LoggerManager mgr;
        return mgr;
    }

    LoggerPtr GetRootLogger(){
        return GetLoggerManager().getRoot();
    }

    LoggerPtr GetLogger(std::string_view name){
        return  GetLoggerManager().getLogger(name);
    }
}