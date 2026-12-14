#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustUnitPostCombatHeal : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x235a130
    static const char * GetTypeName();
    // XP2 declaration 0x235a140
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24334d0
    virtual ~AdjustUnitPostCombatHeal();
    // XP2 declaration 0x24c5400
    AdjustUnitPostCombatHeal();
private:
    int m_iHealAmount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
