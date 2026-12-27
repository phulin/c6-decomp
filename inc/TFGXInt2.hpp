#pragma once

#include "Libraries.hpp"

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
