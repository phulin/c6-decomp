#pragma once

#include "FixedPointT.hpp"

#include <cmath>
#include <limits>

// Linux XP2 RVA 0x1fcc8c0
template<unsigned int Precision>
FixedPointT<Precision>::FixedPointT(const FixedPointT& source) {
    *this = source;
}

// Linux XP2 RVA 0x1fcdc00
template<unsigned int Precision>
FixedPointT<Precision>& FixedPointT<Precision>::operator=(const FixedPointT& source) {
    m_rawValue = source.m_rawValue;
    return *this;
}

// Linux XP2 RVA 0x1fceb50
template<unsigned int Precision>
FixedPointT<Precision>::FixedPointT(float source) {
    *this = source;
}

// Linux XP2 RVA 0x1fceb70
template<unsigned int Precision>
FixedPointT<Precision>& FixedPointT<Precision>::operator=(float source) {
    constexpr unsigned scale = 1u << Precision;
    const float whole = std::floor(source);
    // cvttss2si yields the indefinite integer on NaN and overflow.
    const auto truncate = [](float v) {
        return v >= -2147483648.0f && v < 2147483648.0f
            ? static_cast<int>(v) : std::numeric_limits<int>::min();
    };
    const unsigned fraction = truncate((source - whole) * scale);
    m_rawValue = static_cast<int>((static_cast<unsigned>(truncate(whole)) << Precision) |
                                  (fraction & (scale - 1)));
    return *this;
}

// Linux XP2 RVA 0x1fe2170
template<unsigned int Precision>
float FixedPointT<Precision>::AsFloat() const {
    constexpr unsigned scale = 1u << Precision;
    return static_cast<float>(m_rawValue >> Precision) +
           static_cast<float>(m_rawValue & (scale - 1)) / scale;
}

// Linux XP2 RVA 0x2c9b110
template<unsigned int Precision>
const int FixedPointT<Precision>::GetRaw() const {
    return m_rawValue;
}

// Linux XP2 RVA 0x1fceb60
template<unsigned int Precision>
FixedPointT<Precision>::FixedPointT() : m_rawValue(0) {}

// Linux XP2 RVA 0x1fcdc10
template<unsigned int Precision>
FixedPointT<Precision>& FixedPointT<Precision>::operator=(int source) {
    m_rawValue = static_cast<int>(static_cast<unsigned>(source) << Precision);
    return *this;
}

// Linux XP2 RVA 0x21c1020
template<unsigned int Precision>
void FixedPointT<Precision>::SetRaw(int rawValue) {
    m_rawValue = rawValue;
}

// Linux XP2 RVA 0x1fcc8b0
template<unsigned int Precision>
FixedPointT<Precision>::FixedPointT(int source) {
    *this = source;
}

// Linux XP2 RVA 0x1fccdb0
template<unsigned int Precision>
int FixedPointT<Precision>::AsInt() const {
    return m_rawValue >> Precision;
}

// Linux XP2 RVA 0x1fe5230
template<unsigned int Precision>
bool FixedPointT<Precision>::operator==(const FixedPointT& rhs) const {
    return m_rawValue == rhs.m_rawValue;
}

// Linux XP2 RVA 0x1fe5360
template<unsigned int Precision>
bool FixedPointT<Precision>::operator!=(const FixedPointT& rhs) const {
    return m_rawValue != rhs.m_rawValue;
}

// Linux XP2 RVA 0x1fe4bb0
template<unsigned int Precision>
bool FixedPointT<Precision>::operator<(const FixedPointT& rhs) const {
    return m_rawValue < rhs.m_rawValue;
}

// Linux XP2 RVA 0x2036900
template<unsigned int Precision>
bool FixedPointT<Precision>::operator<=(const FixedPointT& rhs) const {
    return m_rawValue <= rhs.m_rawValue;
}

// Linux XP2 RVA 0x1fe2b30
template<unsigned int Precision>
bool FixedPointT<Precision>::operator>(const FixedPointT& rhs) const {
    return m_rawValue > rhs.m_rawValue;
}

// Linux XP2 RVA 0x1fe2b20
template<unsigned int Precision>
bool FixedPointT<Precision>::operator>=(const FixedPointT& rhs) const {
    return m_rawValue >= rhs.m_rawValue;
}

// Linux XP2 RVA 0x1fe5330
template<unsigned int Precision>
FixedPointT<Precision>& FixedPointT<Precision>::operator+=(const FixedPointT& rhs) {
    m_rawValue = static_cast<int>(static_cast<unsigned>(m_rawValue) + rhs.m_rawValue);
    return *this;
}

// Linux XP2 RVA 0x20037f0
template<unsigned int Precision>
FixedPointT<Precision>& FixedPointT<Precision>::operator-=(const FixedPointT& rhs) {
    m_rawValue = static_cast<int>(static_cast<unsigned>(m_rawValue) - rhs.m_rawValue);
    return *this;
}

// Linux XP2 RVA 0x1fe2590
template<unsigned int Precision>
FixedPointT<Precision>& FixedPointT<Precision>::operator*=(const FixedPointT& rhs) {
    const auto product = std::int64_t{m_rawValue} * rhs.m_rawValue;
    m_rawValue = static_cast<int>(product >> Precision);
    return *this;
}

// Linux XP2 RVA 0x20dece0
template<unsigned int Precision>
FixedPointT<Precision>& FixedPointT<Precision>::operator/=(const FixedPointT& rhs) {
    const auto scaled = std::int64_t{m_rawValue} * (1u << Precision);
    m_rawValue = static_cast<int>(scaled / rhs.m_rawValue);
    return *this;
}

// Linux XP2 RVA 0x1fceae0
template<unsigned int Precision>
FixedPointT<Precision> FixedPointT<Precision>::operator+(const FixedPointT& rhs) const {
    FixedPointT result;
    result.m_rawValue = static_cast<int>(static_cast<unsigned>(m_rawValue) + rhs.m_rawValue);
    return result;
}

// Linux XP2 RVA 0x1fe4aa0
template<unsigned int Precision>
FixedPointT<Precision> FixedPointT<Precision>::operator-(const FixedPointT& rhs) const {
    FixedPointT result;
    result.m_rawValue = static_cast<int>(static_cast<unsigned>(m_rawValue) - rhs.m_rawValue);
    return result;
}

// Linux XP2 RVA 0x1fceb20
template<unsigned int Precision>
FixedPointT<Precision> FixedPointT<Precision>::operator*(const FixedPointT& rhs) const {
    FixedPointT result;
    result.m_rawValue = static_cast<int>((std::int64_t{m_rawValue} * rhs.m_rawValue) >> Precision);
    return result;
}

// Linux XP2 RVA 0x1fe55e0
template<unsigned int Precision>
FixedPointT<Precision> FixedPointT<Precision>::operator/(const FixedPointT& rhs) const {
    FixedPointT result;
    result.m_rawValue = static_cast<int>((std::int64_t{m_rawValue} * (1u << Precision)) / rhs.m_rawValue);
    return result;
}

// Linux XP2 RVA 0x1fe5580
template<unsigned int Precision>
FixedPointT<Precision> FixedPointT<Precision>::operator-() const {
    FixedPointT result;
    result.m_rawValue = static_cast<int>(0u - m_rawValue);
    return result;
}

// Linux XP2 RVA 0x20de360
template<unsigned int Precision>
int FixedPointT<Precision>::Floor() const {
    return m_rawValue >> Precision;
}

// Linux XP2 RVA 0x20de330
template<unsigned int Precision>
int FixedPointT<Precision>::Ceil() const {
    return (m_rawValue >> Precision) + ((m_rawValue & ((1u << Precision) - 1)) != 0);
}

// Linux XP2 RVA 0x206f400
template<unsigned int Precision>
int FixedPointT<Precision>::Round() const {
    return (m_rawValue >> Precision) + ((m_rawValue >> (Precision - 1)) & 1);
}

// Linux XP2 RVA 0x20037b0
template<unsigned int Precision>
bool FixedPointT<Precision>::IsPositive() const {
    return m_rawValue >= 0;
}

// Linux XP2 RVA 0x294b900
template<unsigned int Precision>
bool FixedPointT<Precision>::IsPositive(int value) const {
    return value >= 0;
}

// Linux XP2 RVA 0x206dc10
template<unsigned int Precision>
bool FixedPointT<Precision>::IsZero() const {
    return m_rawValue == 0;
}

// Linux XP2 RVA 0x2003760
template<unsigned int Precision>
FixedPointT<Precision> FixedPointT<Precision>::Abs() const {
    if (m_rawValue >= 0) return *this;
    return *this * FixedPointT(-1);
}

// Linux XP2 RVA 0x294ae50
template<unsigned int Precision>
FixedPointT<Precision> FixedPointT<Precision>::AddClamped(const FixedPointT& rhs, bool* overflow) const {
    FixedPointT result;
    // Unsigned distances can represent the full span between the signed limits.
    if (IsPositive(rhs.m_rawValue)) {
        if (static_cast<unsigned>(rhs.m_rawValue) > static_cast<unsigned>(MAX_POSITIVE_RAW_VALUE) - m_rawValue) {
            result.m_rawValue = MAX_POSITIVE_RAW_VALUE;
            if (overflow) *overflow = true;
            return result;
        }
    } else if (0u - rhs.m_rawValue > static_cast<unsigned>(m_rawValue) - MAX_NEGATIVE_RAW_VALUE) {
        result.m_rawValue = MAX_NEGATIVE_RAW_VALUE;
        if (overflow) *overflow = true;
        return result;
    }
    result.m_rawValue = m_rawValue + rhs.m_rawValue;
    return result;
}

// Linux XP2 RVA 0x1fe7310
template<unsigned int Precision>
FixedPointT<Precision> FixedPointT<Precision>::ScaleByPercentage(
    const FixedPointT& rhs, bool* overflow) const {
    FixedPointT result;
    const FixedPointT divisor(100);
    const auto value = std::int64_t{m_rawValue} * rhs.m_rawValue / divisor.m_rawValue;
    if (overflow && (value < INT32_MIN || value > INT32_MAX)) *overflow = true;
    result.m_rawValue = static_cast<int>(value);
    return result;
}

// Linux XP2 RVA 0x2b9c990
template<unsigned int Precision>
FixedPointT<Precision> FixedPointT<Precision>::ScaleByPercentageClamped(
    const FixedPointT& rhs, bool* overflow) const {
    FixedPointT result;
    const FixedPointT divisor(100);
    const auto value = std::int64_t{m_rawValue} * rhs.m_rawValue / divisor.m_rawValue;
    if (value > MAX_POSITIVE_RAW_VALUE) {
        result.m_rawValue = MAX_POSITIVE_RAW_VALUE;
        if (overflow) *overflow = true;
    } else if (value < MAX_NEGATIVE_RAW_VALUE) {
        result.m_rawValue = MAX_NEGATIVE_RAW_VALUE;
        if (overflow) *overflow = true;
    } else {
        result.m_rawValue = static_cast<int>(value);
    }
    return result;
}

// Linux XP2 RVA 0x2be5a30
template<unsigned int Precision>
FixedPointT<Precision> FixedPointT<Precision>::ScaleByPercentageInvertedClamped(
    const FixedPointT& rhs, bool* overflow) const {
    if (rhs.m_rawValue != 0) {
        FixedPointT result;
        const FixedPointT multiplier(100);
        const auto value = std::int64_t{m_rawValue} * multiplier.m_rawValue / rhs.m_rawValue;
        if (value > MAX_POSITIVE_RAW_VALUE) {
            result.m_rawValue = MAX_POSITIVE_RAW_VALUE;
            if (overflow) *overflow = true;
        } else if (value < MAX_NEGATIVE_RAW_VALUE) {
            result.m_rawValue = MAX_NEGATIVE_RAW_VALUE;
            if (overflow) *overflow = true;
        } else {
            result.m_rawValue = static_cast<int>(value);
        }
        return result;
    }
    return *this;
}
