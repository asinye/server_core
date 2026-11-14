#include "yukin/logger/log_level.h"
#include <array>
#include <algorithm>
#include <cctype>
#include <string>

namespace yukin
{
    std::string_view LogLevel::ToString(Level level) noexcept
    {
        switch (level)
        {
#define XX(name)               \
    case Level::LOG_LV_##name: \
        return #name;
            YUKIN_LOG_LEVEL(XX)
#undef XX
        }
        return "UNKOWN";
    }
    /*读取配置*/
    LogLevel::Level LogLevel::FromString(std::string_view Level) noexcept
    {
        std::array<char, 6> tmp{};
        std::transform(Level.begin(), Level.end(), tmp.begin(), [](unsigned char a)
                       { return static_cast<char>(std::toupper(a)); });
        // 注意string_view不会截断，理解为字符数组，注意处理前后字符长度
        const std::string_view upper_value(tmp.data(), Level.size());
#define XX(name)              \
    if (upper_value == #name) \
        return Level::LOG_LV_##name;
        YUKIN_LOG_LEVEL(XX)
#undef XX

        return Level::LOG_LV_OFF;
    }
}