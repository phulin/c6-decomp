#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustCityPopulationCreateUnit : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x23cf0e0
    static const char * GetTypeName();
    // XP2 declaration 0x23cf0f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24376d0
    virtual ~AdjustCityPopulationCreateUnit();
    // XP2 declaration 0x25ec520
    AdjustCityPopulationCreateUnit();
private:
    int m_Amount;  // 0x8
    GameCore::UnitTypes m_UnitType;  // 0xc
};

} // namespace xp2::GameEffects::Effects
