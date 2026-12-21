#pragma once

#include "FAutoVariable.hpp"
#include "FAutoArchive.hpp"
#include <memory>
#include <utility>

template<class T, class Owner>
__attribute__((always_inline)) const T& FAutoVariable<T, Owner>::get() const { return m_value; }

// Linux XP2 RVA 0x1fe7230
// Linux XP2 RVA 0x243b3d0
template<class T, class Owner>
T& FAutoVariable<T, Owner>::edit() {
    if (m_owner) m_owner->touch(*this);
    return m_value;
}

template<class T, class Owner>
FAutoVariable<T, Owner>::operator const T&() const { return m_value; }

template<class T, class Owner>
FAutoVariable<T, Owner>::operator const T*() const { return &m_value; }

template<class T, class Owner>
const T* FAutoVariable<T, Owner>::operator->() const { return &m_value; }

// Linux XP2 RVA 0x1fd2a50
template<class T, class Variable>
void CopyAssignmentDo(Variable& variable, const T& value, std::true_type) {
    if (std::addressof(variable.get()) != std::addressof(value)) variable.edit() = value;
}

// Linux XP2 RVA 0x1fd2a40
// Linux XP2 RVA 0x1fe7170
template<class T, class Variable>
void CopyAssignment(Variable& variable, const T& value) {
    CopyAssignmentDo(variable, value, std::is_copy_assignable<T>{});
}

// Linux XP2 RVA 0x243b240
template<class T, class Variable>
void MoveAssignmentDo(Variable& variable, T&& value, std::true_type) {
    variable.edit() = std::move(value);
}

// Linux XP2 RVA 0x243b230
template<class T, class Variable>
void MoveAssignment(Variable& variable, T&& value) {
    MoveAssignmentDo(variable, std::move(value), std::is_move_assignable<T>{});
}

// XP2 emits the move overload out of line, but folds const-reference
// assignment into the caller and keeps the CopyAssignment call.
template<class T, class Owner>
__attribute__((always_inline)) FAutoVariable<T, Owner>& FAutoVariable<T, Owner>::operator=(const T& rhs) {
    CopyAssignment(*this, rhs);
    return *this;
}

// Linux XP2 RVA 0x243b220
template<class T, class Owner>
FAutoVariable<T, Owner>& FAutoVariable<T, Owner>::operator=(T&& rhs) {
    MoveAssignment(*this, std::move(rhs));
    return *this;
}
