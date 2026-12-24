#include "Windows/Interlocked.hpp"

extern "C" {

// Linux Civ6 VA 0x2d87fc8
std::int32_t _InterlockedCompareExchange(volatile std::int32_t* target, std::int32_t value, std::int32_t expected) {
    return __sync_val_compare_and_swap(target, expected, value);
}

// Linux Civ6 VA 0x2d88017
std::int32_t _InterlockedDecrement(volatile std::int32_t* target) { return __sync_sub_and_fetch(target, 1); }

// Linux Civ6 VA 0x2d8806c
std::int64_t _InterlockedExchange64(volatile std::int64_t* target, std::int64_t value) {
    return __sync_lock_test_and_set(target, value);
}

// Linux Civ6 VA 0x2d880c5
std::int32_t _InterlockedIncrement(volatile std::int32_t* target) { return __sync_add_and_fetch(target, 1); }
}
