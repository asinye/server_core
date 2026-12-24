#include<array>
#include<cstdarg>
#include<cstdio>
#include<memory>
#include<new>
#include<ostream>
#include<vector>

#include"yukin/logger/log.h"
#include"yukin/utils/system_utils.h"
#include"yukin/utils/thread_utils.h"

#include"logger/buffer.h"
#include"logger/buffer_config.h"
#include"logger/log_record.h"
#include"logger/logger_impl.h"

namespace yukin::detail{
    struct LogLine::Impl final{
        Impl(Logger& logger,LogLevel::Level level,u32 line,std::string_view file_name)
            :m_logger(logger),m_level(level),m_line(line),m_fileName(file_name)
            ,m_timestamp(std::chrono::system_clock::now()),m_elasped(GetElapsedTime())
            ,m_threadId(GetThreadId()),m_fiberId(GetFiberId()),m_threadName(GetThreadName())
            ,m_streamBuffer(m_inlineBuffer),m_stream(&m_streamBuffer){}
        [[nodiscard]] LogRecordView getRecord() const noexcept{
            return {
                m_level,
                m_logger.getName(),
                m_inlineBuffer.view(),
                m_timestamp,
                m_elasped,
                m_threadId,
                m_fiberId,
                m_threadName,
                m_fileName,
                m_line
            };
        }
        Logger& m_logger;
        LogLevel::Level m_level;
        u32 m_line=0;
        std::string_view m_fileName;
        std::chrono::system_clock::time_point m_timestamp;
        std::chrono::steady_clock::duration m_elasped;
        u64 m_threadId=0;
        u64 m_fiberId=0;
        std::string_view m_threadName;
        InlineBuffer<LOG_MESSAGE_INLINE_CAPACITY> m_inlineBuffer;
        SmallStreamBuffer<LOG_MESSAGE_INLINE_CAPACITY> m_streamBuffer;
        std::ostream m_stream;
    };

    LogLine::LogLine(Logger& logger,LogLevel::Level level,u32 line,std::string_view file_name){
        static_assert(sizeof(Impl)<=LOG_LINE_IMPL_SIZE,"LogLine inline implementation storage is to small");
        static_assert(alignof(Impl)<=alignof(std::max_align_t),"Never");
        //指定位置创建了一个对象
        std::construct_at(reinterpret_cast<Impl*>(m_implStorage),logger,level,line,file_name);
    }

    LogLine::Impl& LogLine::getImpl() noexcept{
        return *std::launder(reinterpret_cast<Impl*>(m_implStorage));
    }
    LogLine::~LogLine() noexcept{
        Impl &impl=getImpl();
        LoggerAccess::Submit(impl.m_logger,impl.getRecord());
        std::destroy_at(&impl);
    }
    std::ostream&  LogLine::stream() noexcept{
        return getImpl().m_stream;
    }
    void LogPrintf(Logger& logger,LogLevel::Level level,u32 line,std::string_view file_name,const char* format,...){
        LogLine log_line(logger,level,line,file_name);
        if(format==nullptr){
            log_line.stream()<<"<null-format>";
            return;
        }
        std::array<char,PRINGTF_FORNAT_INLINE_CAPACITY> inline_buffer;
        va_list arguments;
        va_list arguments_copy;
        va_start(arguments,format);
        va_copy(arguments_copy,arguments);
        const int required_size=std::vsnprintf(inline_buffer.data(),inline_buffer.size(),format,arguments);
        va_end(arguments);
        if(required_size<0){
            va_end(arguments_copy);
            log_line.stream()<<"<format-error>";
            return;
        }
        
    }
}