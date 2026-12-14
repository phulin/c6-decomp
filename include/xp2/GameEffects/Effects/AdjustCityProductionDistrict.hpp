#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustCityProductionDistrict : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x23474f0
    static const char * GetTypeName();
    // XP2 declaration 0x2347500
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24313e0
    virtual ~AdjustCityProductionDistrict();
    // XP2 declaration 0x2476840
    AdjustCityProductionDistrict();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
