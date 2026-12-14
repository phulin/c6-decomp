#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustCityExtraAmenityForLuxuryDiversity : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x23ce9d0
    static const char * GetTypeName();
    // XP2 declaration 0x23ce9e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2437610
    virtual ~AdjustCityExtraAmenityForLuxuryDiversity();
    // XP2 declaration 0x25ea4e0
    AdjustCityExtraAmenityForLuxuryDiversity();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
