#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustUnitStrengthReductionForDamageModifier : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x235b770
    static const char * GetTypeName();
    // XP2 declaration 0x235b780
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2433730
    virtual ~AdjustUnitStrengthReductionForDamageModifier();
    // XP2 declaration 0x24c9b10
    AdjustUnitStrengthReductionForDamageModifier();
private:
    int m_iAmount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
