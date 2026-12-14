#pragma once

#include <cstdint>

namespace GameCore {
template<class T>
struct IndexList {
    static bool IsValidIndex(const auto& values, std::uint32_t i) { return i < values.size(); }
    static T& At(auto& values, std::uint32_t i, T& fallback) {
        return IsValidIndex(values, i) ? values[i] : fallback;
    }
    static void Reset(auto& values, T& fallback, auto count) {
        fallback.reset();
        values.clear();
        values.resize(count());
    }
};
} // namespace GameCore
