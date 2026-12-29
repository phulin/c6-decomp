#pragma once

#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"

// FAutoVariable.h:462, inlined in ChangeFavoredProductionYieldModifier at 0x242c22a.
template<class T, class Owner>
__attribute__((always_inline)) FAutoVariable<T, Owner>& FAutoVariable<T, Owner>::operator+=(const T& rhs) {
    return *this = m_value + rhs;
}

// FAutoVariable.h:439, inlined in AnalyzeIncome at 0x20a46d1.
template<class T, class Owner>
__attribute__((always_inline)) T FAutoVariable<T, Owner>::operator+(const T& rhs) const {
    return m_value + rhs;
}

// FAutoVariable.h:446, inlined in AnalyzeForces at 0x214a89e.
template<class T, class Owner>
__attribute__((always_inline)) T FAutoVariable<T, Owner>::operator-(const T& rhs) const {
    return m_value - rhs;
}

// FAutoVariable.h:453, inlined in TryPurchasePlot at 0x20a4a94.
template<class T, class Owner>
__attribute__((always_inline)) FAutoVariable<T, Owner>& FAutoVariable<T, Owner>::operator-=(const T& rhs) {
    return *this = m_value - rhs;
}
