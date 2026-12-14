#pragma once

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <limits>

namespace c6 {
template<unsigned Bits>
struct FixedPointT {
    static_assert(Bits > 0 && Bits < 32);
    using Raw = std::int32_t;
    static constexpr auto scale = std::uint32_t{1} << Bits;

    Raw raw = 0;
    constexpr bool operator==(const FixedPointT&) const = default;
    constexpr Raw AsInt() const { return AsInt(raw); }
    constexpr Raw Round() const { return Round(raw); }
    FixedPointT& operator=(float value) {
        raw = FromFloat(value);
        return *this;
    }
    constexpr FixedPointT AddClamped(const FixedPointT& other, bool* overflow) const {
        return {AddClamped(raw, other.raw, overflow)};
    }

    static constexpr Raw AsInt(Raw value) { return value >> Bits; }
    static constexpr Raw Round(Raw value) { return AsInt(value) + ((value >> (Bits - 1)) & 1); }
    static Raw FromFloat(float value) {
        const float whole = std::floor(value);
        const auto truncate = [](float v) {
            return v >= -2147483648.0f && v < 2147483648.0f
                ? static_cast<Raw>(v) : std::numeric_limits<Raw>::min();
        };
        const auto fraction = truncate((value - whole) * scale);
        return static_cast<Raw>((std::uint32_t(truncate(whole)) << Bits) | (fraction & (scale - 1)));
    }
    static constexpr Raw AddClamped(Raw a, Raw b, bool* overflow) {
        const auto sum = static_cast<std::int64_t>(a) + b;
        const auto result = std::clamp<std::int64_t>(sum, INT32_MIN, INT32_MAX);
        if (overflow && result != sum) *overflow = true;
        return static_cast<Raw>(result);
    }
};
} // namespace c6
