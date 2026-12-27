#pragma once

#include "Libraries.hpp"

struct FGXVector2;
struct FGXVector3;

struct FGXVector4 {
    union {
        struct {
            float x;
            float y;
            float z;
            float w;
        };
        float Elements[4];
    };
    FGXVector4();
    FGXVector4(int);
    FGXVector4(float);
    FGXVector4(const float *);
    FGXVector4(float, float, float, float);
    FGXVector4(const FGXVector3 &, float);
    FGXVector4(const FGXVector2 &, const FGXVector2 &);
    bool equal(const FGXVector4 &, float) const;
    void set(float, float, float, float);
    void set(const FGXVector3 &);
    void set(const FGXVector2 &);
    void set(const FGXVector2 &, const FGXVector2 &);
    void set(const FGXVector3 &, float);
    void set(float, const FGXVector3 &);
    void set(const FGXVector2 &, float, float);
    void set(float, const FGXVector2 &, float);
    void set(float, float, const FGXVector2 &);
    bool operator==(const FGXVector4 &) const;
    bool operator!=(const FGXVector4 &) const;
    FGXVector4 operator-() const;
    FGXVector4 operator+() const;
    FGXVector4 operator+(FGXVector4) const;
    FGXVector4 operator-(FGXVector4) const;
    FGXVector4 operator*(FGXVector4) const;
    FGXVector4 operator*(float) const;
    FGXVector4 operator/(float) const;
    FGXVector4 & operator+=(const FGXVector4 &);
    FGXVector4 & operator-=(const FGXVector4 &);
    FGXVector4 & operator*=(float);
    FGXVector4 & operator/=(float);
    FGXVector4 & operator*=(const FGXVector4 &);
    FGXVector4 cross(const FGXVector4 &) const;
    float dot(FGXVector4) const;
    FGXVector4 & normalize();
    float length() const;
    float length_sqr() const;
    FGXVector2 xy() const;
    FGXVector2 zw() const;
    FGXVector2 yx() const;
    FGXVector3 xyz() const;
    static FGXVector4 ZERO();
    static FGXVector4 UNIT_X();
    static FGXVector4 UNIT_Y();
    static FGXVector4 UNIT_Z();
    static FGXVector4 UNIT_W();
};
