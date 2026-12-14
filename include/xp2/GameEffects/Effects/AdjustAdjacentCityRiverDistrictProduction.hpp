#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustAdjacentCityRiverDistrictProduction : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x23ccf70
    static const char * GetTypeName();
    // XP2 declaration 0x23ccf80
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2437340
    virtual ~AdjustAdjacentCityRiverDistrictProduction();
    // XP2 declaration 0x25e33c0
    AdjustAdjacentCityRiverDistrictProduction();
private:
    int m_ProductionModifier;  // 0x8
};

} // namespace xp2::GameEffects::Effects
