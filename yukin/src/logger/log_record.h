#ifndef YUKIN_LOG_RECORD_H
#define YUKIN_LOG_RECORD_H

#include<cstdint>
#include<chrono>
#include<source_location>
#include<string_view>

#include"yukin/logger/log_level.h"
#include"macros.h"

namespace yukin::detail{
    /*日志器包含日志内容，日志名，日志时间*/
    struct LogRecordView{
        LogLevel::Level m_level= LogLevel::Level::LOG_LV_DEBUG;
        std::string_view m_loggername="";
        std::string_view m_message="";
        std::chrono::steady_clock::time_point m_timestamp;
        std::chrono::steady_clock::duration m_elapsed;
        u64 m_threadID;
        u64 m_fiberID;
        std::string_view m_threadName="";
        std::string_view m_functionName="";
        //代替一些文件宏比如__LINE__,__FILE__
        std::source_location m_location; 
    };
}


#endif