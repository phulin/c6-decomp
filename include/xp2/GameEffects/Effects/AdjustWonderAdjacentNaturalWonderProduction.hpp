#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustWonderAdjacentNaturalWonderProduction : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x23d8860
    static const char * GetTypeName();
    // XP2 declaration 0x23d8870
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24386e0
    virtual ~AdjustWonderAdjacentNaturalWonderProduction();
    // XP2 declaration 0x2615e60
    AdjustWonderAdjacentNaturalWonderProduction();
private:
    GameCore::FeatureTypes m_Feature;  // 0x8
    int m_amount;  // 0xc
};

} // namespace xp2::GameEffects::Effects
