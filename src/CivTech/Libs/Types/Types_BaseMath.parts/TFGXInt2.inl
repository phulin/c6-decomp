#pragma once

#include "CivTech/Libs/Types/Types_BaseMath.h"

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
