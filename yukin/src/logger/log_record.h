#ifndef YUKIN_SRC_LOGGER_LOG_RECORD_H
#define YUKIN_SRC_LOGGER_LOG_RECORD_H

#include<cstdint>
#include<chrono>
#include<string_view>

#include"yukin/logger/log_level.h"
#include"yukin/macros.h"

namespace yukin::detail{
    /*日志记录包含日志内容，日志名，日志时间*/
    struct LogRecordView{
        LogLevel::Level m_level= LogLevel::Level::LOG_LV_DEBUG;
        std::string_view m_loggername="";
        std::string_view m_message="";
        std::chrono::system_clock::time_point m_timestamp;
        std::chrono::steady_clock::duration m_elapsed;
        u64 m_threadID;
        u64 m_fiberID;
        std::string_view m_threadName="";
        std::string_view m_fileName="";
        u32 m_line = 0;//行号
    };
}


#endif
