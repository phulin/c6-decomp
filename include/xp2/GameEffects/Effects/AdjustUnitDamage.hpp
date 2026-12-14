#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustUnitDamage : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x23569b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432d90
    virtual ~AdjustUnitDamage();
private:
    int m_iDamageAmount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
