#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustCityHousingFromGreatPeople : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x2346fb0
    static const char * GetTypeName();
    // XP2 declaration 0x2346fc0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431320
    virtual ~AdjustCityHousingFromGreatPeople();
    // XP2 declaration 0x2474800
    AdjustCityHousingFromGreatPeople();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
