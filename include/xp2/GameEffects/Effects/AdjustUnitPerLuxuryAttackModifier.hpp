#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustUnitPerLuxuryAttackModifier : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x2359f70
    static const char * GetTypeName();
    // XP2 declaration 0x2359f80
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2433490
    virtual ~AdjustUnitPerLuxuryAttackModifier();
    // XP2 declaration 0x24c4940
    AdjustUnitPerLuxuryAttackModifier();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
