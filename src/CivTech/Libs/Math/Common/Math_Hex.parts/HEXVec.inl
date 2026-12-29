#pragma once

#include "CivTech/Libs/Math/Common/Math_Hex.h"

// Linux XP2 RVA 0x2166bb0
inline HEXVec::HEXVec(float xx, float yy) : v{xx, yy, -xx - yy, 1.0f} {}

// Linux XP2 RVA 0x2167980
inline HEXVec::HEXVec(const HEXVec& rhs) : v{rhs.x, rhs.y, rhs.z, 1.0f} {}

// Inlined at Linux XP2 0x2cf8e5f (Math_Hex.h:249-251).
inline __attribute__((always_inline)) HEXVec HEXVec::operator/=(float fVal) {
    x /= fVal;
    y /= fVal;
    z = -x - y;
    return *this;
}

// Inlined at Linux XP2 0x2d02d0a (Math_Hex.h:233).
inline __attribute__((always_inline)) HEXVec HEXVec::operator/(float fVal) const {
    return HEXVec(x / fVal, y / fVal);
}

// Inlined at Linux XP2 0x2160ea1 (Math_Hex.h:227).
inline __attribute__((always_inline)) HEXVec HEXVec::operator-(const HEXVec& rhs) const {
    return HEXVec(x - rhs.x, y - rhs.y);
}

// Inlined at Linux XP2 0x2161092 (Math_Hex.h:242-243).
inline __attribute__((always_inline)) HEXVec HEXVec::operator-=(const HEXVec& rhs) {
    x -= rhs.x;
    y -= rhs.y;
    z = -x - y;
    return *this;
}

// Inlined at Linux XP2 0x2160fcb (Math_Hex.h:259).
inline __attribute__((always_inline)) bool HEXVec::operator!=(const HEXVec& rhs) const {
    return x != rhs.x || y != rhs.y || z != rhs.z;
}
