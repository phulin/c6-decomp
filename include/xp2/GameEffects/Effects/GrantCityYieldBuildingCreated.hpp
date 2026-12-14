#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class GrantCityYieldBuildingCreated : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x2369de0
    static const char * GetTypeName();
    // XP2 declaration 0x2369df0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24343f0
    virtual ~GrantCityYieldBuildingCreated();
    // XP2 declaration 0x24e39a0
    GrantCityYieldBuildingCreated();
private:
    GameCore::YieldTypes m_Yield;  // 0x8
    int m_BuildingProductionPercent;  // 0xc
    bool m_bIncludeWonder;  // 0x10
};

} // namespace xp2::GameEffects::Effects
