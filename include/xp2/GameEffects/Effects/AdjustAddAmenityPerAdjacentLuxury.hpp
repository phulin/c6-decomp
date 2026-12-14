#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustAddAmenityPerAdjacentLuxury : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x2344830
    static const char * GetTypeName();
    // XP2 declaration 0x2344840
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2430f90
    virtual ~AdjustAddAmenityPerAdjacentLuxury();
    // XP2 declaration 0x246c5b0
    AdjustAddAmenityPerAdjacentLuxury();
private:
    bool m_AddAmenity;  // 0x8
};

} // namespace xp2::GameEffects::Effects
