#pragma once

#include "FAutoVariableAccess.inl"

// Linux XP2 RVA 0x2b32fc0
template<class T, class Owner>
FAutoVariable<T, Owner>::FAutoVariable(const AutoVariableString& name, FAutoArchive& owner)
    : FAutoVariableBase(name, owner), m_owner(&owner), m_value() {}

// Linux XP2 RVA 0x2b33030
template<class T, class Owner>
FAutoVariable<T, Owner>::FAutoVariable(
    const AutoVariableString& name, FAutoArchive& owner, T&& value, bool track)
    : FAutoVariableBase(name, owner, track), m_owner(&owner), m_value(std::move(value)) {}

// Linux XP2 RVA 0x2b33be0
// Linux XP2 RVA 0x2b3e120
template<class T, class Owner>
FAutoVariable<T, Owner>::~FAutoVariable() {
    if (m_owner) m_owner->remove(*this);
}

// Linux XP2 RVA 0x2b3f2e0
template<class T, class Owner>
uint64 FAutoVariable<T, Owner>::GetOwnerID() const {
    return m_owner ? m_owner->GetID() : 0;
}

// Linux XP2 RVA 0x28acce0
// Linux XP2 RVA 0x28b09d0
// Linux XP2 RVA 0x28b14e0
// Linux XP2 RVA 0x2b49a00
template<class T, class Owner>
void FAutoVariable<T, Owner>::reset() {
    m_value = T();
}

// Linux XP2 RVA 0x2b49260
template<class T, class Owner>
void FAutoVariable<T, Owner>::clearDelta() {}

// Linux XP2 RVA 0x28b0ce0
// Linux XP2 RVA 0x2b491d0
// Linux XP2 RVA 0x2c20dc0
template<class T, class Owner>
void FAutoVariable<T, Owner>::load(Serialization::IStream& input) {
    input >> m_value;
}

// Linux XP2 RVA 0x2b491e0
template<class T, class Owner>
void FAutoVariable<T, Owner>::loadDelta(Serialization::IStream& input) {
    load(input);
}

// Linux XP2 RVA 0x28b0d00
// Linux XP2 RVA 0x2b491f0
template<class T, class Owner>
void FAutoVariable<T, Owner>::dummyLoadDelta(Serialization::IStream& input) {
    T discard;
    input >> discard;
}

// Linux XP2 RVA 0x2b49240
// Linux XP2 RVA 0x2c20e30
template<class T, class Owner>
void FAutoVariable<T, Owner>::save(Serialization::OStream& output) const {
    output << m_value;
}

// Linux XP2 RVA 0x2b49250
template<class T, class Owner>
void FAutoVariable<T, Owner>::saveDelta(Serialization::OStream& output) const {
    save(output);
}
