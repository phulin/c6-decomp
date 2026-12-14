#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustBuildingYieldModifier : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x2345690
    static const char * GetTypeName();
    // XP2 declaration 0x23456a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24310e0
    virtual ~AdjustBuildingYieldModifier();
    // XP2 declaration 0x246f6e0
    AdjustBuildingYieldModifier();
private:
    GameCore::BuildingTypes m_Building;  // 0x8
    GameCore::YieldTypes m_Yield;  // 0xc
    int m_Amount;  // 0x10
};

} // namespace xp2::GameEffects::Effects
