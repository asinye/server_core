#ifndef YUKIN_INCLUDE_YUKIN_LOGGER_APPENDER_H
#define YUKIN_INCLUDE_YUKIN_LOGGER_APPENDER_H

#include<memory>
#include<string>

#include "yukin/logger/log_level.h"
#include "yukin/export.h"

namespace yukin{
    namespace detail{
        //接口与实现隔离,纯接口类，不需要对象，里面定义了只使用类里的哪些操作
        class AppenderAccess;
    }
    class YUKIN_API Appender final{
        public:
        //类里面的所用成员函数的实现通过内部类impl实现
        class Impl;
        ~Appender() = default;
        Appender(const Appender&)=delete;
        Appender &operator=(const Appender &)=delete;
        Appender(const Appender&&)=delete;
        Appender &operator=(const Appender &&)=delete;

        //过滤日志等级
        void setLevel(LogLevel::Level level) noexcept;
        [[nodiscard]] LogLevel::Level getLevel() const noexcept;
        
        //应用缓冲区写入操作系统的缓冲区
        void flush();
        //操作系统的写入硬盘的缓冲区
        void sync();
        private:
        explicit Appender(std::unique_ptr<Impl> impl) noexcept;
        std::unique_ptr<Impl> m_impl;
        friend class detail::AppenderAccess;
    };

    using AppenderPtr = std::unique_ptr<Appender>;

    [[nodiscard]] YUKIN_API AppenderPtr MakeStdoutAppender();
    [[nodiscard]] YUKIN_API AppenderPtr MakeFileAppender(std::string file_name);
    
}

#endif