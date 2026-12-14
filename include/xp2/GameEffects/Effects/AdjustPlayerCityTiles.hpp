#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerCityTiles : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x234e280
    static const char * GetTypeName();
    // XP2 declaration 0x234e290
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431fe0
    virtual ~AdjustPlayerCityTiles();
    // XP2 declaration 0x24936c0
    AdjustPlayerCityTiles();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
