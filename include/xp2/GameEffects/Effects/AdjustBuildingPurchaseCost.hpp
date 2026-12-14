#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustBuildingPurchaseCost : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x2345400
    static const char * GetTypeName();
    // XP2 declaration 0x2345410
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24310a0
    virtual ~AdjustBuildingPurchaseCost();
    // XP2 declaration 0x246ec20
    AdjustBuildingPurchaseCost();
private:
    GameCore::BuildingTypes m_eBuildingType;  // 0x8
    int m_iAmount;  // 0xc
};

} // namespace xp2::GameEffects::Effects
