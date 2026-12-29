#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resolution.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x203c6b0
inline uint32 Resolution::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x242c460
inline const ResolutionEffectReferenceCollection & Resolution::GetEffects() const {
    return m_Effects;
}

// Linux XP2 RVA 0x203c670
inline uint32 Resolution::GetTypeHash() const {
    return m_ResolutionTypeHash;
}

// Linux XP2 RVA 0x2c4f380
inline bool Resolution::IsInjectionOnly() const {
    return m_InjectionOnly;
}

// Linux XP2 RVA 0x2104310
inline const char * Resolution::GetResolutionType() const {
    return m_ResolutionType.c_str();
}

// Linux XP2 RVA 0x2c5f5f0
inline const char * Resolution::GetValidationLua() const {
    return m_ValidationLua.IsValid() ? m_ValidationLua.Get().c_str() : nullptr;
}

// Linux XP2 RVA 0x2037af0
inline uint32 Resolution::GetAITargetChooserHash() const {
    return m_AITargetChooserHash;
}

// Linux XP2 RVA 0x2038950
inline uint32 Resolution::GetTargetKindHash() const {
    return m_TargetKindHash;
}

// Linux XP2 RVA 0x280cd30
inline uint32 Resolution::GetResolutionTypeHash() const {
    return m_ResolutionTypeHash;
}

} // namespace GameCore::Definition
