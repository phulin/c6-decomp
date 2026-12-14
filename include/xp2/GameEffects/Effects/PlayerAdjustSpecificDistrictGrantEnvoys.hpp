#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class PlayerAdjustSpecificDistrictGrantEnvoys : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x2370220
    static const char * GetTypeName();
    // XP2 declaration 0x2370230
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2434c20
    virtual ~PlayerAdjustSpecificDistrictGrantEnvoys();
    // XP2 declaration 0x24f7130
    PlayerAdjustSpecificDistrictGrantEnvoys();
private:
    GameCore::DistrictTypes m_District;  // 0x8
    int m_Amount;  // 0xc
};

} // namespace xp2::GameEffects::Effects
