#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerBuildingFavor : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23d3010
    static const char * GetTypeName();
    // XP2 declaration 0x23d3020
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2437d40
    virtual ~AdjustPlayerBuildingFavor();
    // XP2 declaration 0x25fd470
    AdjustPlayerBuildingFavor();
private:
    GameCore::BuildingTypes m_eBuilding;  // 0x8
    int m_iFavor;  // 0xc
};

} // namespace xp2::GameEffects::Effects
