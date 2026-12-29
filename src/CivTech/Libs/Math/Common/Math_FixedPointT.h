#pragma once

#include "Reconstruction/inc/Libraries.hpp"

using RawValueType = int;

template<unsigned int PRECISION>
class FixedPointT {
protected:
    RawValueType m_rawValue;
public:
    static const int MAX_MAGNITUDE = 8388607;
    static const int MAX_POSITIVE_RAW_VALUE = 2147483647;
    static const int MAX_NEGATIVE_RAW_VALUE = -2147483648;
    // XP2 declaration 0x1fceb60
    FixedPointT();
    // XP2 declaration 0x1fcc8c0
    FixedPointT(const FixedPointT & kSource);
    // XP2 declaration 0x1fcc8b0
    FixedPointT(int iSource);
    // XP2 declaration 0x1fceb50
    FixedPointT(float fSource);
    // XP2 declaration 0x1fcdc00
    FixedPointT & operator=(const FixedPointT & kSource);
    // XP2 declaration 0x1fcdc10
    FixedPointT & operator=(int iSource);
    // XP2 declaration 0x1fceb70
    FixedPointT & operator=(float fSource);
    // XP2 declaration 0x1fe5330
    FixedPointT & operator+=(const FixedPointT & rhs);
    // XP2 declaration 0x20037f0
    FixedPointT & operator-=(const FixedPointT & rhs);
    // XP2 declaration 0x1fe2590
    FixedPointT & operator*=(const FixedPointT & rhs);
    // XP2 declaration 0x20dece0
    FixedPointT & operator/=(const FixedPointT & rhs);
    // XP2 declaration 0x1fceae0
    FixedPointT operator+(const FixedPointT & rhs) const;
    // XP2 declaration 0x294ae50
    FixedPointT AddClamped(const FixedPointT & rhs, bool * pbOverflowed) const;
    // XP2 declaration 0x1fe7310
    FixedPointT ScaleByPercentage(const FixedPointT & rhs, bool * pbOverflowed) const;
    // XP2 declaration 0x2b9c990
    FixedPointT ScaleByPercentageClamped(const FixedPointT & rhs, bool * pbOverflowed) const;
    FixedPointT ScaleByPercentageInverted(const FixedPointT &, bool *) const;
    // XP2 declaration 0x2be5a30
    FixedPointT ScaleByPercentageInvertedClamped(const FixedPointT & rhs, bool * pbOverflowed) const;
    // XP2 declaration 0x1fe4aa0
    FixedPointT operator-(const FixedPointT & rhs) const;
    // XP2 declaration 0x1fe5580
    FixedPointT operator-() const;
    // XP2 declaration 0x1fceb20
    FixedPointT operator*(const FixedPointT & rhs) const;
    // XP2 declaration 0x1fe55e0
    FixedPointT operator/(const FixedPointT & rhs) const;
    // XP2 declaration 0x1fe5230
    bool operator==(const FixedPointT & rhs) const;
    // XP2 declaration 0x1fe5360
    bool operator!=(const FixedPointT & rhs) const;
    // XP2 declaration 0x1fe4bb0
    bool operator<(const FixedPointT & rhs) const;
    // XP2 declaration 0x2036900
    bool operator<=(const FixedPointT & rhs) const;
    // XP2 declaration 0x1fe2b30
    bool operator>(const FixedPointT & rhs) const;
    // XP2 declaration 0x1fe2b20
    bool operator>=(const FixedPointT & rhs) const;
    // XP2 declaration 0x1fccdb0
    int AsInt() const;
    // XP2 declaration 0x1fe2170
    float AsFloat() const;
    float AsFloatFrac() const;
    // XP2 declaration 0x20de360
    int Floor() const;
    // XP2 declaration 0x20de330
    int Ceil() const;
    // XP2 declaration 0x206f400
    int Round() const;
    // XP2 declaration 0x2003760
    FixedPointT Abs() const;
    bool IsFractional() const;
    // XP2 declaration 0x20037b0
    bool IsPositive() const;
    // XP2 declaration 0x206dc10
    bool IsZero() const;
    // XP2 declaration 0x2c9b110
    const int GetRaw() const;
    // XP2 declaration 0x21c1020
    void SetRaw(int rawValue);
protected:
    // XP2 declaration 0x294b900
    bool IsPositive(RawValueType rawValue) const;
};

using RawValueUnsignedType = unsigned int;
