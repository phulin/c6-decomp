#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustUnitHolyCitiesCombatModifier : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x2358770
    static const char * GetTypeName();
    // XP2 declaration 0x2358780
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2433160
    virtual ~AdjustUnitHolyCitiesCombatModifier();
    // XP2 declaration 0x24bd850
    AdjustUnitHolyCitiesCombatModifier();
private:
    int m_iAmount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
