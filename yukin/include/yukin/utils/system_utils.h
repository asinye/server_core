#ifndef YUKIN_INCLUDE_YUKIN_UTILS_SYSTEM_UTILS_H
#define YUKIN_INCLUDE_YUKIN_UTILS_SYSTEM_UTILS_H 

#include<chrono>
#include"yukin/macros.h"
#include"yukin/export.h"

namespace yukin{
    [[nodiscard]] YUKIN_API std::chrono::steady_clock::duration GetElapsedTime() noexcept;
    [[nodiscard]] YUKIN_API u64 GetFiberId() noexcept;
}

#endif