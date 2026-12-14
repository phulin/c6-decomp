#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustAdjacentCityRiverBuildingProduction : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x23cce90
    static const char * GetTypeName();
    // XP2 declaration 0x23ccea0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2437320
    virtual ~AdjustAdjacentCityRiverBuildingProduction();
    // XP2 declaration 0x25e2e60
    AdjustAdjacentCityRiverBuildingProduction();
private:
    int m_ProductionModifier;  // 0x8
};

} // namespace xp2::GameEffects::Effects
