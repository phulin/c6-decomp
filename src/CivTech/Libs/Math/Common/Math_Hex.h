#pragma once

#include "CivTech/Libs/Math/Common/Math_Scalar.h"


struct FGXVector3;
struct FGXVector4;

struct HEXVec {
    union {
        struct {
            float x;
            float y;
            float z;
        };
        float v[4];
    };
    static const HEXVec TRANSLATIONS[6];
    static const HEXVec TRANSLATIONS_CLOCKWISE[6];
    static const HEXVec ZERO;
    // XP2 declaration 0x21679a0
    HEXVec();
    // XP2 declaration 0x2166bb0
    HEXVec(float xx, float yy);
    // XP2 declaration 0x2126330
    HEXVec(float xx, float yy, float zz);
    // XP2 declaration 0x2167980
    HEXVec(const HEXVec & rhs);
    HEXVec(const FGXVector4);
    HEXVec(const FGXVector4 *);
    operator FGXVector4 *();
    operator FGXVector3 *();
    operator const FGXVector3 *() const;
    operator const FGXVector4 *() const;
    void set(float, float);
    void set(float, float, float);
    void set(HEXVec);
    float dot(const HEXVec &) const;
    float length() const;
    float distance(const HEXVec &) const;
    float hex_length() const;
    float hex_distance(const HEXVec &) const;
    bool hex_withinedgedistance(float) const;
    HEXVec operator+(const HEXVec &) const;
    HEXVec operator-(const HEXVec & rhs) const;
    HEXVec operator*(float) const;
    HEXVec operator/(float fVal) const;
    HEXVec operator+=(const HEXVec & rhs);
    HEXVec operator-=(const HEXVec & rhs);
    HEXVec operator*=(float);
    HEXVec operator/=(float fVal);
    bool operator==(const HEXVec &) const;
    bool operator!=(const HEXVec & rhs) const;
    HEXVec operator-();
};

struct HEXVec;

#include "CivTech/Libs/Types/Types_BaseMath.h"

struct HEXVec_i {
    union {
        struct {
            int i;
            int j;
            int k;
        };
        int v[3];
    };
    static const HEXVec_i TRANSLATIONS[6];
    static const HEXVec_i TRANSLATIONS_CLOCKWISE[6];
    static const HEXVec_i ZERO;
    // XP2 declaration 0x2d076e0
    HEXVec_i();
    // XP2 declaration 0x20df9f0
    HEXVec_i(int ii, int jj);
    // XP2 declaration 0x20e3300
    HEXVec_i(int ii, int jj, int kk);
    // XP2 declaration 0x2d06b60
    HEXVec_i(const HEXVec_i & rhs);
    HEXVec_i(const FGXInt3 &);
    HEXVec_i(const FGXInt2 &);
    int dot(const HEXVec_i & rhs) const;
    int hex_length() const;
    int hex_distance(const HEXVec_i & RHS) const;
    void set(int rhsX, int rhsY);
    void set(int, int, int);
    void set(HEXVec_i);
    HEXVec_i operator+(const HEXVec_i & rhs) const;
    // XP2 declaration 0x2d06b30
    HEXVec_i operator+=(const HEXVec_i & rhs);
    HEXVec_i operator*(const int rhs) const;
    HEXVec_i operator*=(const int);
    HEXVec_i operator-(const HEXVec_i & rhs) const;
    HEXVec_i operator-=(const HEXVec_i &);
    HEXVec_i operator-() const;
    bool operator==(const HEXVec_i & rhs) const;
    bool operator!=(const HEXVec_i &) const;
    operator HEXVec() const;
    operator const int *() const;
};

struct HEXVec;
struct HEXVec_i;

namespace Hex {

// XP2 declaration 0x2cfc3e0
HEXVec Round(const HEXVec & pIn);
// XP2 declaration 0x21679b0
HEXVec * RoundArray(HEXVec * pOut, const HEXVec * pIn, unsigned int uiNum);
// XP2 declaration 0x2166be0
HEXVec_i RoundToInt(const HEXVec & pIn);

} // namespace Hex

inline HEXVec::HEXVec() : v{0.0f, 0.0f, 0.0f, 1.0f} {}
inline HEXVec::HEXVec(float xx, float yy, float zz) : v{xx, yy, zz, 1.0f} {}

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

#include <algorithm>
#include <cstdlib>

// Inlined at Linux XP2 0x26fa8fe and 0x21cee55 (Math_Hex.h:383).
// XP2 uses signed products and sums for plot-coordinate differences.
inline __attribute__((always_inline)) int HEXVec_i::dot(const HEXVec_i& rhs) const {
    return i * rhs.i + j * rhs.j + k * rhs.k;
}

// Inlined at Linux XP2 0x2a44b99 (Math_Hex.h:419).
inline __attribute__((always_inline)) HEXVec_i HEXVec_i::operator+(const HEXVec_i& rhs) const {
    return HEXVec_i(i + rhs.i, j + rhs.j, k + rhs.k);
}

// Inlined at Linux XP2 0x26f1659 and 0x26f49b7 (Math_Hex.h:433).
inline __attribute__((always_inline)) HEXVec_i HEXVec_i::operator-(const HEXVec_i& rhs) const {
    return HEXVec_i(int(unsigned(i) - unsigned(rhs.i)), int(unsigned(j) - unsigned(rhs.j)),
                    int(unsigned(k) - unsigned(rhs.k)));
}

// Inlined at Linux XP2 0x2d06920 (Math_Hex.h:445).
inline __attribute__((always_inline)) bool HEXVec_i::operator==(const HEXVec_i& rhs) const {
    return i == rhs.i && j == rhs.j && k == rhs.k;
}

// Inlined at Linux XP2 0x21cece1 (Math_Hex.h:388-391).
inline __attribute__((always_inline)) int HEXVec_i::hex_length() const {
    const int a = std::abs(i);
    const int b = std::abs(j);
    const int c = std::abs(k);
    const int ab = a + b;
    const int ac = a + c;
    const int bc = b + c;
    return std::min(std::min(bc, ac), ab);
}

// Inlined at Linux XP2 0x21cecdc (Math_Hex.h:394).
inline __attribute__((always_inline)) int HEXVec_i::hex_distance(const HEXVec_i & rhs) const {
    return (*this - rhs).hex_length();
}

// Inlined at Linux XP2 0x2a44b7d (Math_Hex.h:426).
inline __attribute__((always_inline)) HEXVec_i HEXVec_i::operator*(int rhs) const {
    return HEXVec_i(i * rhs, j * rhs);
}

// Linux XP2 RVA 0x2d06b60
inline HEXVec_i::HEXVec_i(const HEXVec_i& rhs) : i(rhs.i), j(rhs.j), k(rhs.k) {}

// Inlined at Linux XP2 0x2d05736 (Math_Hex.h:399-401).
inline __attribute__((always_inline)) void HEXVec_i::set(int rhsX, int rhsY) {
    i = rhsX;
    j = rhsY;
    k = int(0u - unsigned(i) - unsigned(j));
}

inline HEXVec_i::HEXVec_i() : i(0), j(0), k(0) {}
inline HEXVec_i HEXVec_i::operator+=(const HEXVec_i& rhs) {
    const unsigned sumI = unsigned(rhs.i) + unsigned(i);
    i = int(sumI);
    const unsigned sumJ = unsigned(rhs.j) + unsigned(j);
    j = int(sumJ);
    k = int(0u - sumI - sumJ);
    return *this;
}

namespace Hex {

// Linux XP2 RVA 0x20d2140
// Linux XP2 RVA 0x20d21d0
// Linux XP2 RVA 0x20d7830
// Linux XP2 RVA 0x20d78c0
// Linux XP2 RVA 0x20ee4c0
// Linux XP2 RVA 0x20ef850
// Linux XP2 RVA 0x23b6040
// Linux XP2 RVA 0x2a44850
template<class Visitor>
void EnumerateNeighborhood(const HEXVec_i & center, unsigned radius, Visitor & visit) {
    const int aIndex[6] = {1, 2, 0, 4, 5, 3};
    visit(center);
    for (unsigned ring = 1; ring <= radius; ++ring) {
        for (unsigned side = 0; side < 6; ++side) {
            const HEXVec_i corner = center + HEXVec_i::TRANSLATIONS[side] * static_cast<int>(ring);
            visit(corner);
            for (unsigned step = 1; step < ring; ++step) {
                visit(corner + HEXVec_i::TRANSLATIONS[aIndex[side]] * static_cast<int>(step));
            }
        }
    }
}

} // namespace Hex

// Linux XP2 RVA 0x20df9f0
inline HEXVec_i::HEXVec_i(int ii, int jj) : i(ii), j(jj), k(int(0u - unsigned(ii) - unsigned(jj))) {}

// Linux XP2 RVA 0x20e3300
inline HEXVec_i::HEXVec_i(int ii, int jj, int kk) : i(ii), j(jj), k(kk) {}

#include "CivTech/Libs/Math/SSE/Math_Scalar_SSE.h"

namespace Hex {

inline HEXVec_i RoundToInt(const HEXVec& input) {
    HEXVec rounded;
    RoundArray(&rounded, &input, 1);
    return HEXVec_i(Math::float_to_int(rounded.x), Math::float_to_int(rounded.y));
}

inline HEXVec Round(const HEXVec& input) {
    HEXVec rounded;
    RoundArray(&rounded, &input, 1);
    return rounded;
}

} // namespace Hex

namespace Hex {

// Linux XP2 RVA 0x21679b0
inline HEXVec* RoundArray(HEXVec* output, const HEXVec* input, unsigned count) {
    for (unsigned i = 0; i < count; ++i) {
        HEXVec rounded;
        rounded.x = Math::round(input[i].x);
        rounded.y = Math::round(input[i].y);
        rounded.z = Math::round(input[i].z);
        const float sum = rounded.x + rounded.y + rounded.z;
        if (sum != 0.0f) {
            // Correct the coordinate furthest from its input, breaking ties in x, y, z order.
            HEXVec error;
            if (sum > 0.0f) {
                error.x = input[i].x - rounded.x;
                error.y = input[i].y - rounded.y;
                error.z = input[i].z - rounded.z;
            } else {
                error.x = rounded.x - input[i].x;
                error.y = rounded.y - input[i].y;
                error.z = rounded.z - input[i].z;
            }
            float smallest = error.x < error.y ? error.x : error.y;
            if (error.z < smallest) smallest = error.z;
            if (smallest == error.x) rounded.x = -(rounded.y + rounded.z);
            else if (smallest == error.y) rounded.y = -(rounded.x + rounded.z);
            else rounded.z = -(rounded.x + rounded.y);
        }
        output[i] = rounded;
    }
    return output;
}

} // namespace Hex

namespace Hex {

// Linux XP2 RVA 0x2a44b30
template<class Visitor>
void EnumerateRing(const HEXVec_i & center, unsigned radius, Visitor & visit) {
    const int aIndex[6] = {1, 2, 0, 4, 5, 3};
    if (!radius) {
        visit(center);
        return;
    }
    for (unsigned side = 0; side < 6; ++side) {
        const HEXVec_i corner = center + HEXVec_i::TRANSLATIONS[side] * static_cast<int>(radius);
        visit(corner);
        for (unsigned step = 1; step < radius; ++step) {
            visit(corner + HEXVec_i::TRANSLATIONS[aIndex[side]] * static_cast<int>(step));
        }
    }
}

// Linux XP2 RVA 0x2a44de0
template<class Visitor>
void EnumerateRingClockwise(const HEXVec_i & center, unsigned radius, Visitor & visit) {
    const int aIndex[6] = {2, 3, 4, 5, 0, 1};
    if (!radius) {
        visit(center);
        return;
    }
    for (unsigned side = 0; side < 6; ++side) {
        const HEXVec_i corner = center + HEXVec_i::TRANSLATIONS_CLOCKWISE[side] * static_cast<int>(radius);
        visit(corner);
        for (unsigned step = 1; step < radius; ++step) {
            visit(corner + HEXVec_i::TRANSLATIONS_CLOCKWISE[aIndex[side]] * static_cast<int>(step));
        }
    }
}

} // namespace Hex
