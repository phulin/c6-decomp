#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustCityAmenitiesFromGovernors : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x23a29a0
    static const char * GetTypeName();
    // XP2 declaration 0x23a29b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2435a10
    virtual ~AdjustCityAmenitiesFromGovernors();
    // XP2 declaration 0x2578210
    AdjustCityAmenitiesFromGovernors();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
