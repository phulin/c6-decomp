#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustDistrictAdjacentNaturalWonderProduction : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x23cfcc0
    static const char * GetTypeName();
    // XP2 declaration 0x23cfcd0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2437850
    virtual ~AdjustDistrictAdjacentNaturalWonderProduction();
    // XP2 declaration 0x25f0560
    AdjustDistrictAdjacentNaturalWonderProduction();
private:
    GameCore::FeatureTypes m_Feature;  // 0x8
    int m_ProductionModifier;  // 0xc
};

} // namespace xp2::GameEffects::Effects
