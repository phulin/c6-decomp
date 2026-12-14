#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustCityAmenitiesFromGreatPeople : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x2346100
    static const char * GetTypeName();
    // XP2 declaration 0x2346110
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24311b0
    virtual ~AdjustCityAmenitiesFromGreatPeople();
    // XP2 declaration 0x24711e0
    AdjustCityAmenitiesFromGreatPeople();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
