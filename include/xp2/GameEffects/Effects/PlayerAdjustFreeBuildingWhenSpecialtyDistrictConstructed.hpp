#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x236ff90
    static const char * GetTypeName();
    // XP2 declaration 0x236ffa0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2434bc0
    virtual ~PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed();
    // XP2 declaration 0x24f6120
    PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed();
};

} // namespace xp2::GameEffects::Effects
