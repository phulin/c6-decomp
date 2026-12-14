#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerAutoThemedBuilding : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x234e170
    static const char * GetTypeName();
    // XP2 declaration 0x234e180
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431fc0
    virtual ~AdjustPlayerAutoThemedBuilding();
    // XP2 declaration 0x2493160
    AdjustPlayerAutoThemedBuilding();
private:
    GameCore::BuildingTypes m_eBuilding;  // 0x8
};

} // namespace xp2::GameEffects::Effects
