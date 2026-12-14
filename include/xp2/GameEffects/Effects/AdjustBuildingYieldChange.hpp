#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustBuildingYieldChange : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x23a2010
    static const char * GetTypeName();
    // XP2 declaration 0x23a2020
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2435930
    virtual ~AdjustBuildingYieldChange();
    // XP2 declaration 0x2575c70
    AdjustBuildingYieldChange();
private:
    GameCore::BuildingTypes m_Building;  // 0x8
    GameCore::YieldTypes m_Yield;  // 0xc
    int m_Amount;  // 0x10
    bool m_bCityStatesOnly;  // 0x14
};

} // namespace xp2::GameEffects::Effects
