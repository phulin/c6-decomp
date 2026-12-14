#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerBanCityProduction : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23d2800
    static const char * GetTypeName();
    // XP2 declaration 0x23d2810
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2437c80
    virtual ~AdjustPlayerBanCityProduction();
    // XP2 declaration 0x25fb430
    AdjustPlayerBanCityProduction();
private:
    GameCore::BuildingTypes m_eBuilding;  // 0x8
    GameCore::DistrictTypes m_eDistrict;  // 0xc
    GameCore::ProjectTypes m_eProject;  // 0x10
    bool m_bDistrictBuildings;  // 0x14
};

} // namespace xp2::GameEffects::Effects
