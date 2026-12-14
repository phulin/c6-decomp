#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustBuildingYieldModifiersForDistrict : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x23a2230
    static const char * GetTypeName();
    // XP2 declaration 0x23a2240
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2435950
    virtual ~AdjustBuildingYieldModifiersForDistrict();
    // XP2 declaration 0x25761d0
    AdjustBuildingYieldModifiersForDistrict();
private:
    GameCore::DistrictTypes m_District;  // 0x8
    GameCore::YieldTypes m_Yield;  // 0xc
    int m_Amount;  // 0x10
};

} // namespace xp2::GameEffects::Effects
