#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/BaseEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustUnitCombatUnitCapture : public GameEffects::Effects::BaseEffect {
public:
    // XP2 declaration 0x23a9020
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24364b0
    // XP2 declaration 0x24364e0
    virtual ~AdjustUnitCombatUnitCapture();
    // XP2 declaration 0x2593db0
    AdjustUnitCombatUnitCapture();
private:
    GameEffects::Instance * m_pGameEffects;  // 0x8
    GameEffects::ModifierId m_ModifierId;  // 0x10
    GameEffects::ModifierObjectReference m_Owner;  // 0x28
    bool m_bCanCapture;  // 0x38
    GameCore::UnitTypes m_eCapturedUnitType;  // 0x3c
};

} // namespace xp2::GameEffects::Effects
