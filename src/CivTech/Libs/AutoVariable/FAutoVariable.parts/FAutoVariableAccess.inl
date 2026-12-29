#pragma once

#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include <memory>
#include <utility>

// XP2 inlines the dirty-set update into both edit and prefix increment.
__forceinline void FAutoArchive::touch(FAutoVariableBase& variable) {
    dirty.insert(&variable);
}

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

// Linux XP2 RVA 0x299de40
template<class T, class Owner>
bool FAutoVariable<T, Owner>::operator==(const T& rhs) const {
    return m_value == rhs;
}

// Linux XP2 RVA 0x2bfd320
template<class T, class Owner>
bool FAutoVariable<T, Owner>::operator!=(const T& rhs) const {
    return m_value != rhs;
}

// Inlined in Edge::AddNewRoute at 0x2bf93bb and RemoveCurrentRoute at 0x2bf9427.
template<class T, class Owner>
__attribute__((always_inline)) T& FAutoVariable<T, Owner>::operator++() {
    if (m_owner) m_owner->touch(*this);
    return ++m_value;
}

// XP2 FAutoVariable.h:493-496 marks the value dirty before saving the
// previous value (Quests::Manager::AttemptNewQuests at 0x26a7eb7).
template<class T, class Owner>
__attribute__((always_inline)) T FAutoVariable<T, Owner>::operator++(int) {
    if (m_owner) m_owner->touch(*this);
    T previous = m_value;
    ++m_value;
    return previous;
}

// Inlined in the era countdown at 0x2996cd0.
template<class T, class Owner>
__attribute__((always_inline)) T& FAutoVariable<T, Owner>::operator--() {
    if (m_owner) m_owner->touch(*this);
    return --m_value;
}

template<class T, class Owner>
__attribute__((always_inline)) T FAutoVariable<T, Owner>::operator--(int) {
    T previous = m_value;
    --*this;
    return previous;
}

// Linux XP2 RVA 0x1fd2a50
template<class T, class Variable>
void CopyAssignmentDo(Variable& variable, const T& value, std::true_type) {
    if (std::addressof(variable.m_value) == std::addressof(value)) return;
    if (variable.m_owner) variable.m_owner->touch(variable);
    variable.m_value = value;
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
    if (variable.m_owner) variable.m_owner->touch(variable);
    variable.m_value = std::move(value);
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
