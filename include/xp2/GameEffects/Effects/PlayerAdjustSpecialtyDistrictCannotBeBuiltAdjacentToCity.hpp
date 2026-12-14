#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23700e0
    static const char * GetTypeName();
    // XP2 declaration 0x23700f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2434c00
    virtual ~PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity();
    // XP2 declaration 0x24f6bd0
    PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity();
};

} // namespace xp2::GameEffects::Effects
