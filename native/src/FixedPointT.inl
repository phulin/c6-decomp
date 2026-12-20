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
    const float fraction = static_cast<float>(m_rawValue & (scale - 1)) / scale;
    return static_cast<float>(m_rawValue >> Precision) + fraction;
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
