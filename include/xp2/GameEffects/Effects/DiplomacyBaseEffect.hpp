#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/IModifierEffect.hpp"

namespace xp2::GameEffects::Effects {

class DiplomacyBaseEffect : public GameEffects::IModifierEffect {
public:
    // XP2 declaration 0x2366580
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
    // XP2 declaration 0x2434050
    // XP2 declaration 0x2434060
    virtual ~DiplomacyBaseEffect();
private:
    int m_ScoreVisibility;  // 0x8
    int m_ReasonVisibility;  // 0xc
    int m_ReductionValue;  // 0x10
    int m_ReductionTurns;  // 0x14
    GameEffects::Instance * m_pGameEffects;  // 0x18
    unsigned int m_modifierId;  // 0x20
    GameEffects::PlayerReference m_playerOwner;  // 0x28
    int m_InitialValue;  // 0x30
    int m_MaxValue;  // 0x34
    int m_IncrementValue;  // 0x38
    int m_IncrementTurns;  // 0x3c
    bool m_AccumulationValueSet;  // 0x40
    int m_AccumulationValue;  // 0x44
    bool m_accumulates;  // 0x48
    bool m_updateWhileDead;  // 0x49
};

} // namespace xp2::GameEffects::Effects
