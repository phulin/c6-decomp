#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustCityAmenitiesFromReligion : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x23461e0
    static const char * GetTypeName();
    // XP2 declaration 0x23461f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24311d0
    virtual ~AdjustCityAmenitiesFromReligion();
    // XP2 declaration 0x2471740
    AdjustCityAmenitiesFromReligion();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
