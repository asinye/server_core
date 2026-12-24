/*设计logline类，在构造时获取消息，析构是将日志事件传个appender*/

#ifndef YUKIN_INCLUDE_YUIN_LOGGER_LOG_H
#define YUKIN_INCLUDE_YUIN_LOGGER_LOG_H

#include <cstddef>
#include <iosfwd>
#include <string_view>

#include"yukin/logger/appender.h"
#include"yukin/logger/log_level.h"
#include"yukin/logger/logger.h"
#include"yukin/macros.h"

namespace yukin::detail{
    class YUKIN_API LogLine final{
    public:
        LogLine(Logger& logger,LogLevel::Level level,u32 line,std::string_view file_name);
        ~LogLine() noexcept;
        LogLine(const LogLine&)=delete;
        LogLine& operator=(const LogLine&)=delete;
        LogLine(LogLine &&)=delete;
        LogLine& operator=(LogLine&&)=delete;

        [[nodiscard]] std::ostream& stream() noexcept;

    private:
        struct Impl;

        static constexpr std::size_t LOG_LINE_IMPL_SIZE=1024;
        //获取地址对齐的空间
        alignas(std::max_align_t) std::byte m_implStorage[LOG_LINE_IMPL_SIZE];

        [[nodiscard]] Impl& getImpl() noexcept;
    };

    YUKIN_API void LogPrintf(Logger& logger,LogLevel::Level level,u32 line,std::string_view file_name,const char* format,...);

}

#endif