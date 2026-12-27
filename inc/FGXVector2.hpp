#pragma once

#include "Libraries.hpp"

struct FGXVector2 {
    union {
        struct {
            float x;
            float y;
        };
        float Elements[2];
    };
    FGXVector2();
    FGXVector2(int);
    FGXVector2(float);
    FGXVector2(const float *);
    FGXVector2(float, float);
    void set(float, float);
    float X() const;
    float Y() const;
    bool operator==(const FGXVector2 &) const;
    bool operator!=(const FGXVector2 &) const;
    bool equal(const FGXVector2 &, float) const;
    FGXVector2 operator-() const;
    FGXVector2 operator+() const;
    FGXVector2 operator+(FGXVector2) const;
    FGXVector2 operator+(float) const;
    FGXVector2 operator-(FGXVector2) const;
    FGXVector2 operator-(float) const;
    FGXVector2 operator*(float) const;
    FGXVector2 operator*(FGXVector2) const;
    FGXVector2 operator/(FGXVector2) const;
    FGXVector2 operator/(float) const;
    FGXVector2 & operator+=(const FGXVector2 &);
    FGXVector2 & operator-=(const FGXVector2 &);
    FGXVector2 & operator+=(float);
    FGXVector2 & operator*=(float);
    FGXVector2 & operator/=(float);
    FGXVector2 & operator*=(const FGXVector2 &);
    FGXVector2 & operator/=(const FGXVector2 &);
    float dot(FGXVector2) const;
    FGXVector2 & normalize();
    float length() const;
    float length_sqr() const;
    static FGXVector2 ZERO();
    static FGXVector2 UNIT_X();
    static FGXVector2 UNIT_Y();
};
