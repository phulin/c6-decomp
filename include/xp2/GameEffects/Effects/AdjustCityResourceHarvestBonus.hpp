#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustCityResourceHarvestBonus : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x23a39a0
    static const char * GetTypeName();
    // XP2 declaration 0x23a39b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2435c30
    virtual ~AdjustCityResourceHarvestBonus();
    // XP2 declaration 0x257ddb0
    AdjustCityResourceHarvestBonus();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
