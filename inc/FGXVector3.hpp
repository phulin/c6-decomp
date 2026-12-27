#pragma once

#include "Libraries.hpp"

struct FGXVector2;

struct FGXVector3 {
    union {
        struct {
            float x;
            float y;
            float z;
        };
        float Elements[3];
    };
    FGXVector3();
    FGXVector3(int);
    FGXVector3(float);
    FGXVector3(const float *);
    FGXVector3(float, float, float);
    FGXVector3(const FGXVector2 &);
    FGXVector3(const FGXVector2 &, float);
    void set(float, float, float);
    void set(const FGXVector2 &);
    void set(const FGXVector3 &);
    bool operator==(const FGXVector3 &) const;
    bool operator!=(const FGXVector3 &) const;
    bool equal(const FGXVector3 &, float) const;
    FGXVector3 operator-() const;
    FGXVector3 operator+() const;
    FGXVector3 operator+(FGXVector3) const;
    FGXVector3 operator-(FGXVector3) const;
    FGXVector3 operator*(FGXVector3) const;
    FGXVector3 operator*(float) const;
    FGXVector3 operator/(float) const;
    FGXVector3 & operator+=(const FGXVector3 &);
    FGXVector3 & operator-=(const FGXVector3 &);
    FGXVector3 & operator*=(float);
    FGXVector3 & operator/=(float);
    FGXVector3 & operator*=(const FGXVector3 &);
    FGXVector3 & operator/=(const FGXVector3 &);
    FGXVector3 operator/(const FGXVector3 &) const;
    FGXVector3 cross(const FGXVector3 &) const;
    float dot(FGXVector3) const;
    FGXVector3 & normalize();
    float length() const;
    float length_sqr() const;
    FGXVector2 xy() const;
    FGXVector2 yx() const;
    FGXVector2 yz() const;
    FGXVector2 xz() const;
    float & operator[](unsigned int);
    operator const FGXVector2() const;
    static FGXVector3 ZERO();
    static FGXVector3 UNIT_X();
    static FGXVector3 UNIT_Y();
    static FGXVector3 UNIT_Z();
};
