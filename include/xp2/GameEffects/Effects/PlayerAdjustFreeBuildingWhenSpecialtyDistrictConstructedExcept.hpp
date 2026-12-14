#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x2370010
    static const char * GetTypeName();
    // XP2 declaration 0x2370020
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2434be0
    virtual ~PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept();
    // XP2 declaration 0x24f6680
    PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept();
private:
    GameCore::DistrictTypes m_District;  // 0x8
};

} // namespace xp2::GameEffects::Effects
