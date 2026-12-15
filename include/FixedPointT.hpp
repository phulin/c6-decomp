#pragma once

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <limits>

template<unsigned Bits>
struct FixedPointT {
    static_assert(Bits > 0 && Bits < 32);
    using Raw = std::int32_t;
    static constexpr auto scale = std::uint32_t{1} << Bits;

    Raw raw = 0;

    // Linux XP2 RVA 0x1fceb60
    constexpr FixedPointT() = default;
    // Linux XP2 RVA 0x1fcc8c0
    constexpr FixedPointT(const FixedPointT&) = default;
    // Linux XP2 RVA 0x1fcc8b0
    constexpr FixedPointT(int value) { *this = value; }
    // Linux XP2 RVA 0x1fceb50
    FixedPointT(float value) { *this = value; }

    // Local adapter for already scaled words.
    static constexpr FixedPointT FromRaw(Raw value) {
        FixedPointT result;
        result.SetRaw(value);
        return result;
    }

    // Linux XP2 RVA 0x1fe5230
    constexpr bool operator==(const FixedPointT&) const = default;
    // Linux XP2 RVA 0x1fe5360
    constexpr bool operator!=(const FixedPointT& other) const { return raw != other.raw; }
    // Linux XP2 RVA 0x1fe4bb0
    constexpr bool operator<(const FixedPointT& other) const { return raw < other.raw; }
    // Linux XP2 RVA 0x2036900
    constexpr bool operator<=(const FixedPointT& other) const { return raw <= other.raw; }
    // Linux XP2 RVA 0x1fe2b30
    constexpr bool operator>(const FixedPointT& other) const { return raw > other.raw; }
    // Linux XP2 RVA 0x1fe2b20
    constexpr bool operator>=(const FixedPointT& other) const { return raw >= other.raw; }
    // Linux XP2 RVA 0x1fceae0
    constexpr FixedPointT operator+(const FixedPointT& other) const {
        return FromRaw(static_cast<Raw>(static_cast<std::uint32_t>(raw) + other.raw));
    }
    // Linux XP2 RVA 0x1fe4aa0
    constexpr FixedPointT operator-(const FixedPointT& other) const {
        return FromRaw(static_cast<Raw>(static_cast<std::uint32_t>(raw) - other.raw));
    }
    // Linux XP2 RVA 0x1fe5580
    constexpr FixedPointT operator-() const {
        return FromRaw(static_cast<Raw>(0u - raw));
    }
    // Linux XP2 RVA 0x1fceb20
    constexpr FixedPointT operator*(const FixedPointT& other) const {
        const auto product = std::int64_t{raw} * other.raw;
        return FromRaw(static_cast<Raw>(static_cast<std::uint64_t>(product) >> Bits));
    }
    // Linux XP2 RVA 0x1fe55e0
    constexpr FixedPointT operator/(const FixedPointT& other) const {
        return FromRaw(static_cast<Raw>((std::int64_t{raw} * scale) / other.raw));
    }
    // Linux XP2 RVA 0x2003760
    constexpr FixedPointT Abs() const {
        if (raw >= 0) return *this;
        auto result = *this;
        result *= FixedPointT(-1);
        return result;
    }
    // Linux XP2 RVA 0x1fe5330
    constexpr FixedPointT& operator+=(const FixedPointT& other) {
        raw = static_cast<Raw>(static_cast<std::uint32_t>(raw) + other.raw);
        return *this;
    }
    // Linux XP2 RVA 0x20037f0
    constexpr FixedPointT& operator-=(const FixedPointT& other) {
        raw = static_cast<Raw>(static_cast<std::uint32_t>(raw) - other.raw);
        return *this;
    }
    // Linux XP2 RVA 0x1fe2590
    constexpr FixedPointT& operator*=(const FixedPointT& other) {
        return *this = *this * other;
    }
    // Linux XP2 RVA 0x20dece0
    constexpr FixedPointT& operator/=(const FixedPointT& other) {
        return *this = *this / other;
    }
    // Linux XP2 RVA 0x2c9b110
    constexpr Raw GetRaw() const { return raw; }
    // Linux XP2 RVA 0x21c1020
    constexpr void SetRaw(Raw value) { raw = value; }
    // Linux XP2 RVA 0x1fcdc00
    constexpr FixedPointT& operator=(const FixedPointT&) = default;
    // Linux XP2 RVA 0x1fcdc10
    constexpr FixedPointT& operator=(int value) {
        raw = static_cast<Raw>(static_cast<std::uint32_t>(value) << Bits);
        return *this;
    }
    constexpr Raw AsInt() const { return AsInt(raw); }
    // Linux XP2 RVA 0x1fe2170
    constexpr float AsFloat() const {
        const float fraction = static_cast<float>(raw & (scale - 1)) / scale;
        return static_cast<float>(raw >> Bits) + fraction;
    }
    // Linux XP2 RVA 0x20de360
    constexpr int Floor() const { return raw >> Bits; }
    // Linux XP2 RVA 0x20de330
    constexpr int Ceil() const { return Floor() + ((raw & (scale - 1)) != 0); }
    // Linux XP2 RVA 0x20037b0
    constexpr bool IsPositive() const { return raw >= 0; }
    // Linux XP2 RVA 0x294b900
    constexpr bool IsPositive(Raw value) const { return value >= 0; }
    // Linux XP2 RVA 0x206dc10
    constexpr bool IsZero() const { return raw == 0; }
    constexpr Raw Round() const { return Round(raw); }
    // Linux XP2 RVA 0x1fceb70
    FixedPointT& operator=(float value) {
        raw = FromFloat(value);
        return *this;
    }
    constexpr FixedPointT AddClamped(const FixedPointT& other, bool* overflow) const {
        return FromRaw(AddClamped(raw, other.raw, overflow));
    }

    // Linux XP2 RVA 0x1fe7310
    constexpr FixedPointT ScaleByPercentage(const FixedPointT& percent, bool* overflow) const {
        const auto value = std::int64_t{raw} * percent.raw / FixedPointT{100}.raw;
        if (overflow && (value < INT32_MIN || value > INT32_MAX)) *overflow = true;
        return FromRaw(static_cast<Raw>(value));
    }
    // Linux XP2 RVA 0x2b9c990
    constexpr FixedPointT ScaleByPercentageClamped(const FixedPointT& percent, bool* overflow) const {
        const auto value = std::int64_t{raw} * percent.raw / FixedPointT{100}.raw;
        return FromRaw(ClampRaw(value, overflow));
    }
    // Linux XP2 RVA 0x2be5a30
    constexpr FixedPointT ScaleByPercentageInvertedClamped(const FixedPointT& percent, bool* overflow) const {
        if (percent.raw == 0) return *this;
        const auto value = std::int64_t{raw} * FixedPointT{100}.raw / percent.raw;
        return FromRaw(ClampRaw(value, overflow));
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
        return ClampRaw(std::int64_t{a} + b, overflow);
    }

private:
    static constexpr Raw ClampRaw(std::int64_t value, bool* overflow) {
        const auto result = std::clamp<std::int64_t>(value, INT32_MIN, INT32_MAX);
        if (overflow && result != value) *overflow = true;
        return static_cast<Raw>(result);
    }
};
