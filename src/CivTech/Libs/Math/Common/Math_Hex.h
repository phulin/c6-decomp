#pragma once

#include "Reconstruction/inc/Libraries.hpp"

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
