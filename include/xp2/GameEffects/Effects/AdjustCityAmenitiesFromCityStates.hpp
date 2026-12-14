#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustCityAmenitiesFromCityStates : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x2346020
    static const char * GetTypeName();
    // XP2 declaration 0x2346030
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431190
    virtual ~AdjustCityAmenitiesFromCityStates();
    // XP2 declaration 0x2470c80
    AdjustCityAmenitiesFromCityStates();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
