#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.h"

// Linux XP2 RVA 0x2973fd0
inline int32 GameCore::Definition::RandomEvent::GetHexes() const {
    return m_Hexes;
}

// Linux XP2 RVA 0x2974670
inline bool GameCore::Definition::RandomEvent::IsGlobal() const {
    return m_Global;
}

// Linux XP2 RVA 0x2974940
inline int32 GameCore::Definition::RandomEvent::GetSpacing() const {
    return m_Spacing;
}

// Linux XP2 RVA 0x2752700
inline uint32 GameCore::Definition::RandomEvent::GetEffectOperatorTypeHash() const {
    return m_EffectOperatorTypeHash;
}

// Linux XP2 RVA 0x2a134e0
inline const GameCore::Definition::Feature * GameCore::Definition::RandomEvent::GetNaturalWonderReference() const { return m_NaturalWonderReference; }

// Linux XP2 RVA 0x2a134f0
inline bool GameCore::Definition::RandomEvent::IsUnitTriggered() const {
    return m_UnitTriggered;
}

// Linux XP2 RVA 0x2752720
inline int32 GameCore::Definition::RandomEvent::GetSeverity() const {
    return m_Severity;
}

// Linux XP2 RVA 0x2974a00
inline const GameCore::Definition::RandomEvent_DamageReferenceCollection & GameCore::Definition::RandomEvent::GetDamageCollection() const {
    return m_DamageCollection;
}

// Linux XP2 RVA 0x2973d40
inline int32 GameCore::Definition::RandomEvent::GetDuration() const {
    return m_Duration;
}

// Linux XP2 RVA 0x2974790
inline int32 GameCore::Definition::RandomEvent::GetMovement() const {
    return m_Movement;
}

// Linux XP2 RVA 0x2974ad0
inline const GameCore::Definition::RandomEvent_YieldReferenceCollection & GameCore::Definition::RandomEvent::GetYieldCollection() const {
    return m_YieldCollection;
}

// Linux XP2 RVA 0x2974660
inline uint32 GameCore::Definition::RandomEvent::GetRandomEventTypeHash() const {
    return m_RandomEventTypeHash;
}
