#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class PlayerDistrictCreateUnit : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x2370990
    static const char * GetTypeName();
    // XP2 declaration 0x23709a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2434cc0
    virtual ~PlayerDistrictCreateUnit();
    // XP2 declaration 0x24f8c10
    PlayerDistrictCreateUnit();
private:
    GameCore::DistrictTypes m_DistrictType;  // 0x8
    GameCore::UnitTypes m_UnitType;  // 0xc
};

} // namespace xp2::GameEffects::Effects
