#pragma once

#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include <utility>

// Linux XP2 RVA 0x2df1e20
template<class T, class Owner>
FAutoVariable<T, Owner>::FAutoVariable()
    : FAutoVariableBase(), m_owner(nullptr), m_value() {}

// Linux XP2 RVA 0x2b32fc0
template<class T, class Owner>
FAutoVariable<T, Owner>::FAutoVariable(const AutoVariableString& name, FAutoArchive& owner)
    : FAutoVariableBase(name, owner), m_owner(&owner), m_value() {}

// Linux XP2 RVA 0x293e040
// Linux XP2 RVA 0x2c2af00
template<class T, class Owner>
FAutoVariable<T, Owner>::FAutoVariable(
    const AutoVariableString& name, FAutoArchive& owner, bool callStackTracking)
    : FAutoVariableBase(name, owner, callStackTracking), m_owner(&owner), m_value() {}

// Linux XP2 RVA 0x2b33030
template<class T, class Owner>
FAutoVariable<T, Owner>::FAutoVariable(
    const AutoVariableString& name, FAutoArchive& owner, T&& value, bool track)
    : FAutoVariableBase(name, owner, track), m_owner(&owner), m_value(std::move(value)) {}

// Linux XP2 RVA 0x2b32f80
template<class T, class Owner>
FAutoVariable<T, Owner>::FAutoVariable(
    const AutoVariableString& name, FAutoArchive& owner, const T& value, bool track)
    : FAutoVariableBase(name, owner, track), m_owner(&owner), m_value(value) {}
