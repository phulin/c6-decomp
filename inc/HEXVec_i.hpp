#pragma once

#include "Libraries.hpp"

struct HEXVec;

#include "FGXInt2.hpp"
#include "FGXInt3.hpp"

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
