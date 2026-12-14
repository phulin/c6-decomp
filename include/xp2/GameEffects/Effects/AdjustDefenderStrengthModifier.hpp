#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/BaseEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustDefenderStrengthModifier : public GameEffects::Effects::BaseEffect {
public:
    // XP2 declaration 0x23a4350
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2435d10
    // XP2 declaration 0x2435d40
    virtual ~AdjustDefenderStrengthModifier();
    // XP2 declaration 0x25803a0
    AdjustDefenderStrengthModifier();
private:
    GameEffects::Instance * m_pGameEffects;  // 0x8
    GameEffects::ModifierId m_ModifierId;  // 0x10
    int m_Amount;  // 0x28
    int m_StackPercent;  // 0x2c
};

} // namespace xp2::GameEffects::Effects
