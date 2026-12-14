#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustAllDistrictsPurchaseCost : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x23cd130
    static const char * GetTypeName();
    // XP2 declaration 0x23cd140
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2437380
    virtual ~AdjustAllDistrictsPurchaseCost();
    // XP2 declaration 0x25e3e80
    AdjustAllDistrictsPurchaseCost();
private:
    int m_iAmount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
