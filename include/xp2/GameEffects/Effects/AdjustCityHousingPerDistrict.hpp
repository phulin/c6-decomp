#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustCityHousingPerDistrict : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x23a2f10
    static const char * GetTypeName();
    // XP2 declaration 0x23a2f20
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2435ad0
    virtual ~AdjustCityHousingPerDistrict();
    // XP2 declaration 0x257a250
    AdjustCityHousingPerDistrict();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
