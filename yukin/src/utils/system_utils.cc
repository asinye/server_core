#include"yukin/utils/system_utils.h"

namespace yukin{
    [[nodiscard]] YUKIN_API std::chrono::steady_clock::duration GetElapsedTime() noexcept{
        static const auto START_TIME=std::chrono::steady_clock::now();
        return std::chrono::steady_clock::now()-START_TIME;
    }
    [[nodiscard]] YUKIN_API u64 GetFiberId() noexcept{
        return 0;
    }
}
