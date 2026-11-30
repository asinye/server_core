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
        
    }
}   