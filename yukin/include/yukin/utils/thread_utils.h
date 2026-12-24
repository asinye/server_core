#ifndef YUKIN_INCLUDE_YUKIN_UTILS_THREAD_UTILS_H
#define YUKIN_INCLUDE_YUKIN_UTILS_THREAD_UTILS_H

#include<string>
#include<string_view>
#include"yukin/export.h"
#include"yukin/macros.h"

namespace yukin{
    [[nodiscard]] YUKIN_API u64 GetThreadId() noexcept;
    YUKIN_API void SetThreadName(std::string name);

    [[nodiscard]] YUKIN_API std::string_view GetThreadName() noexcept; 
}

#endif