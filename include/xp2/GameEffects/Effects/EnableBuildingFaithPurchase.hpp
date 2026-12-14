#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class EnableBuildingFaithPurchase : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x23694f0
    static const char * GetTypeName();
    // XP2 declaration 0x2369500
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2434270
    virtual ~EnableBuildingFaithPurchase();
    // XP2 declaration 0x24e0430
    EnableBuildingFaithPurchase();
private:
    GameCore::DistrictTypes m_eDistrict;  // 0x8
};

} // namespace xp2::GameEffects::Effects
