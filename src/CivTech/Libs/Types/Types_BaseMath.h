#pragma once

#include "Reconstruction/inc/Libraries.hpp"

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

template<class Component_T>
struct TFGXInt2 {
    Component_T i;
    Component_T j;
    // XP2 declaration 0x2d07500
    TFGXInt2();
    // XP2 declaration 0x2d06b20
    TFGXInt2(Component_T ii, Component_T jj);
    bool operator==(const TFGXInt2 &) const;
    bool operator!=(const TFGXInt2 &) const;
    TFGXInt2 operator*(TFGXInt2) const;
    TFGXInt2 operator*(Component_T) const;
    TFGXInt2 operator+(TFGXInt2) const;
    TFGXInt2 operator-(TFGXInt2) const;
    TFGXInt2 & operator*=(const TFGXInt2 &);
    TFGXInt2 & operator*=(Component_T);
    TFGXInt2 & operator+=(Component_T);
    TFGXInt2 & operator-=(Component_T);
    // XP2 declaration 0x2d08df0
    TFGXInt2 & operator+=(const TFGXInt2 & rhs);
    TFGXInt2 & operator-=(const TFGXInt2 &);
    // XP2 declaration 0x2d074e0
    void set(Component_T ii, Component_T jj);
    Component_T length_sqr() const;
    bool any() const;
    operator Component_T *();
    operator const Component_T *() const;
};

template<class Component_T>
struct TFGXInt3 {
    Component_T i;
    Component_T j;
    Component_T k;
    TFGXInt3();
    TFGXInt3(Component_T, Component_T, Component_T);
    TFGXInt3 operator+(TFGXInt3) const;
    TFGXInt3 operator-(TFGXInt3) const;
    TFGXInt3 operator+=(const TFGXInt3 &);
    TFGXInt3 operator-=(const TFGXInt3 &);
    void set(Component_T, Component_T, Component_T);
    Component_T length_sqr() const;
    bool any() const;
    operator Component_T *();
    operator const Component_T *() const;
};

using FGXInt2 = TFGXInt2<int>;

using FGXInt3 = TFGXInt3<int>;

// Linux XP2 RVA 0x2d07500
template<class T>
TFGXInt2<T>::TFGXInt2() : i(0), j(0) {}

// Linux XP2 RVA 0x2d06b20
template<class T>
TFGXInt2<T>::TFGXInt2(T ii, T jj) : i(ii), j(jj) {}

// Linux XP2 RVA 0x2d074e0
template<class T>
void TFGXInt2<T>::set(T ii, T jj) {
    i = ii;
    j = jj;
}

// Linux XP2 RVA 0x2d08df0
template<class T>
TFGXInt2<T>& TFGXInt2<T>::operator+=(const TFGXInt2& rhs) {
    i += rhs.i;
    j += rhs.j;
    return *this;
}
