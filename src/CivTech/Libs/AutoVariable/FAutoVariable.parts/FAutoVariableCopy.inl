#pragma once

#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"

// Linux XP2 RVA 0x2833930
// Linux XP2 RVA 0x2c2d3b0
// Non-copyable archived values retain their state when used as a version fallback.
template<class T, class Variable>
void CopyAssignmentDo(Variable&, const T&, std::false_type) {}

// FAutoVariable.h:347, inlined in XP2 ReadVersioned at 0x2118e18.
template<class T, class Owner>
__attribute__((always_inline)) FAutoVariable<T, Owner>& FAutoVariable<T, Owner>::operator=(const FAutoVariable& rhs) {
    CopyAssignment(*this, rhs.get());
    return *this;
}
