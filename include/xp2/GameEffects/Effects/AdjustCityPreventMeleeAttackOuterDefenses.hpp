#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustCityPreventMeleeAttackOuterDefenses : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x23cf250
    static const char * GetTypeName();
    // XP2 declaration 0x23cf260
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2437710
    virtual ~AdjustCityPreventMeleeAttackOuterDefenses();
    // XP2 declaration 0x25ecfa0
    AdjustCityPreventMeleeAttackOuterDefenses();
};

} // namespace xp2::GameEffects::Effects
