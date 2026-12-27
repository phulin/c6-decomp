#pragma once

#include "Libraries.hpp"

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
