#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustCityHousingFromGreatWorks : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x2347090
    static const char * GetTypeName();
    // XP2 declaration 0x23470a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431340
    virtual ~AdjustCityHousingFromGreatWorks();
    // XP2 declaration 0x2474d60
    AdjustCityHousingFromGreatWorks();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
