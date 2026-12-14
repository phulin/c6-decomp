#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustCityExtraDistricts : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x23468a0
    static const char * GetTypeName();
    // XP2 declaration 0x23468b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431280
    virtual ~AdjustCityExtraDistricts();
    // XP2 declaration 0x2472cf0
    AdjustCityExtraDistricts();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
