#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustReligionAmenitiesForMinimumFollowers : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x23d64f0
    static const char * GetTypeName();
    // XP2 declaration 0x23d6500
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2438240
    virtual ~AdjustReligionAmenitiesForMinimumFollowers();
    // XP2 declaration 0x260a780
    AdjustReligionAmenitiesForMinimumFollowers();
private:
    int m_Amenities;  // 0x8
    int m_Followers;  // 0xc
};

} // namespace xp2::GameEffects::Effects
