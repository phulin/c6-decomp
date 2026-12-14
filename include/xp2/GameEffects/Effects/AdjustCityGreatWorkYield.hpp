#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustCityGreatWorkYield : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x2346980
    static const char * GetTypeName();
    // XP2 declaration 0x2346990
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24312a0
    virtual ~AdjustCityGreatWorkYield();
    // XP2 declaration 0x2473250
    AdjustCityGreatWorkYield();
private:
    GameCore::GreatWorkObjectTypes m_eGreatWorkObject;  // 0x8
    GameCore::YieldTypes m_eYieldType;  // 0xc
    int m_iYieldChange;  // 0x10
    int m_iScalingFactor;  // 0x14
};

} // namespace xp2::GameEffects::Effects
