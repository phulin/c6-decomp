#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustUnitDirectLoyaltyDamage : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x23a9350
    static const char * GetTypeName();
    // XP2 declaration 0x23a9360
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2436520
    virtual ~AdjustUnitDirectLoyaltyDamage();
    // XP2 declaration 0x2594880
    AdjustUnitDirectLoyaltyDamage();
private:
    int m_iAmount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
