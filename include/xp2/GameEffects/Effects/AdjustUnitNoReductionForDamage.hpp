#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustUnitNoReductionForDamage : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x2359d00
    static const char * GetTypeName();
    // XP2 declaration 0x2359d10
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2433430
    virtual ~AdjustUnitNoReductionForDamage();
    // XP2 declaration 0x24c3920
    AdjustUnitNoReductionForDamage();
private:
    bool m_bNoReduction;  // 0x8
};

} // namespace xp2::GameEffects::Effects
