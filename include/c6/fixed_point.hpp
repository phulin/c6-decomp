#pragma once

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <limits>
#include <type_traits>

namespace c6 {
template<unsigned Bits>
struct FixedPointT {
    static_assert(Bits > 0 && Bits < 32);
    using Raw = std::int32_t;
    static constexpr auto scale = std::uint32_t{1} << Bits;

    Raw raw = 0;
    constexpr bool operator==(const FixedPointT&) const = default;
    // Linux XP2 RVA 0x2c9b110
    constexpr Raw GetRaw() const { return raw; }
    // Linux XP2 RVA 0x21c1020
    constexpr void SetRaw(Raw value) { raw = value; }
    // Linux XP2 RVA 0x1fcdc10
    template<class I> requires (Bits == 8 && std::is_same_v<I, int>)
    constexpr FixedPointT& operator=(I value) {
        raw = static_cast<Raw>(static_cast<std::uint32_t>(value) << Bits);
        return *this;
    }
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
