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
    
}