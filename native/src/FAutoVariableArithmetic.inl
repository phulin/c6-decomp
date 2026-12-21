#pragma once

#include "FAutoVariableAccess.inl"

// FAutoVariable.h:462, inlined in ChangeFavoredProductionYieldModifier at 0x242c22a.
template<class T, class Owner>
__attribute__((always_inline)) FAutoVariable<T, Owner>& FAutoVariable<T, Owner>::operator+=(const T& rhs) {
    return *this = m_value + rhs;
}
