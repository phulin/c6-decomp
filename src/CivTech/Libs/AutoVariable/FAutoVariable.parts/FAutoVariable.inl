#pragma once

#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "Reconstruction/inc/FGameSyncInterface.hpp"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate1.inl"
#include <Reconstruction/src/Platform/Memory.hpp>
#include "CivTech/Libs/Serialization/Common/Serialization_MemoryStreams.h"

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

// Linux XP2 RVA 0x2692600
template<class T, class Owner>
const AutoVariableString& FAutoVariable<T, Owner>::name() const {
    return m_owner ? *m_owner->getVariableName(*this) : FAutoVariableBase::GetEmptyString();
}

// Linux XP2 RVA 0x2692620
template<class T, class Owner>
void FAutoVariable<T, Owner>::setStackTraceRemark() {}

// Linux XP2 RVA 0x26927b0
template<class T, class Owner>
size_t FAutoVariable<T, Owner>::GetReleaseMemSize() const {
    return FAutoVariableBase::GetReleaseMemSize() + sizeof(m_owner);
}

// Linux XP2 RVA 0x26927c0
template<class T, class Owner>
void FAutoVariable<T, Owner>::SetDeltaDesyncCallback(desyncCallbackFunction desyncCallback) {
    m_owner->SetDeltaDesyncCallback(this, desyncCallback);
}

// Linux XP2 RVA 0x2692800
template<class T, class Owner>
uint32 FAutoVariable<T, Owner>::calculateDataHash(const void* data, size_t size) const {
    return Platform::memhash(data, size);
}

// Linux XP2 RVA 0x2691e40
template<class T, class Owner>
uint32 FAutoVariable<T, Owner>::calculateDataHash() const {
    if (m_owner) {
        Serialization::MemoryOStream& stream = m_owner->GetGameSyncManager()->GetAutoVariableDataStream();
        stream.SetOffset(0);
        stream << m_value;
        return calculateDataHash(stream.GetBytes(), stream.GetOffset());
    }
    return 0;
}
