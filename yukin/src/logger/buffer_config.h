#ifndef YUKIN_SRC_LOGGER_BUFFER_CONFIG_H
#define YUKIN_SRC_LOGGER_BUFFER_CONFIG_H

#include<cstddef>

namespace yukin::detail{
    inline constexpr std::size_t LOG_MESSAGE_INLINE_CAPACITY=128;
    inline constexpr std::size_t PRINGTF_FORNAT_INLINE_CAPACITY=128;
    inline constexpr std::size_t FORMTTED_RECORD_INLINE_CAPACITY=256;
}
#endif