#ifndef YUKIN_INCLUDE_YUKIN_LOGGER_LOG_LEVEL_H
#define YUKIN_INCLUDE_YUKIN_LOGGER_LOG_LEVEL_H

#include <cstdint>
#include <string_view>
#include "yukin/export.h"

#define YUKIN_LOG_LEVEL(f) \
    f(DEBUG)    \
    f(INFO)     \
    f(WARN)     \
    f(ERROR)    \
    f(FATAL)    \
    f(OFF)      
namespace yukin{
    class YUKIN_API LogLevel final{
    public:
        enum class Level:std::uint8_t{
            #define XX(name) LOG_LV_##name,
                YUKIN_LOG_LEVEL(XX)
            #undef XX
        };

        [[nodiscard]] static std::string_view ToString(Level level) noexcept;
        [[nodiscard]] static LogLevel::Level FromString(std::string_view Level) noexcept;


    };
    
}

#endif