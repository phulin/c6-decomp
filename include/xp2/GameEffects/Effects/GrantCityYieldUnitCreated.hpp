#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class GrantCityYieldUnitCreated : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x2369f70
    static const char * GetTypeName();
    // XP2 declaration 0x2369f80
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2434410
    virtual ~GrantCityYieldUnitCreated();
    // XP2 declaration 0x24e3f00
    GrantCityYieldUnitCreated();
private:
    GameCore::YieldTypes m_Yield;  // 0x8
    int m_UnitProductionPercent;  // 0xc
};

} // namespace xp2::GameEffects::Effects
