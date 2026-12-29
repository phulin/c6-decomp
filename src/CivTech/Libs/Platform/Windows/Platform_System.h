#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Platform {

using GENERIC_HMODULE = void *;

} // namespace Platform

#include <atomic>

namespace Platform {

using HostFunction = void (*)();
HostFunction GetProcAddress(const char* name);

// XP2 looks these up on the executable. Cache successful lookups only.
template<class F>
inline F ResolveHostFunction(std::atomic<F>& slot, const char* name) {
    F function = slot.load(std::memory_order_relaxed);
    if (!function) {
        function = reinterpret_cast<F>(Platform::GetProcAddress(name));
        slot.store(function, std::memory_order_relaxed);
    }
    return function;
}

} // namespace Platform
