#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustUnitEnableWallAttackWholeGameSameReligion : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x2356ef0
    static const char * GetTypeName();
    // XP2 declaration 0x2356f00
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432e20
    virtual ~AdjustUnitEnableWallAttackWholeGameSameReligion();
    // XP2 declaration 0x24b5cb0
    AdjustUnitEnableWallAttackWholeGameSameReligion();
};

} // namespace xp2::GameEffects::Effects
