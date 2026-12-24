#ifndef YUKIN_INCLUDE_YUKIN_UTILS_STRING_UTILS_H
#define YUKIN_INCLUDE_YUKIN_UTILS_STRING_UTILS_H 

#include<cstring>
#include<cstdarg>
#include<string_view>

#include"yukin/export.h"

namespace yukin{
    class  YUKIN_API StringUtils final{
        public:
            StringUtils()=delete;
            [[nodiscard]] static std::string WStringToString(std::wstring_view text) noexcept;
            [[nodiscard]] static std::wstring StringToWString(std::string_view text) noexcept;
    };
}

#endif