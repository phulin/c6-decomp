#pragma once

#include "Libraries.hpp"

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
