#pragma once

#include <cstdint>

extern "C" {
std::int32_t _InterlockedCompareExchange(volatile std::int32_t* target, std::int32_t value, std::int32_t expected);
std::int32_t _InterlockedIncrement(volatile std::int32_t* target);
std::int32_t _InterlockedDecrement(volatile std::int32_t* target);
std::int64_t _InterlockedExchange64(volatile std::int64_t* target, std::int64_t value);
}
