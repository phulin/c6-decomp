#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustCityAllMilitaryUnitsProduction : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x23459d0
    static const char * GetTypeName();
    // XP2 declaration 0x23459e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431140
    // XP2 declaration 0x2431170
    virtual ~AdjustCityAllMilitaryUnitsProduction();
    // XP2 declaration 0x2470710
    AdjustCityAllMilitaryUnitsProduction();
private:
    int m_Amount;  // 0x8
    int m_StartEra;  // 0xc
    int m_EndEra;  // 0x10
    GameEffects::ArgumentString m_PromotionClass;  // 0x18
};

} // namespace xp2::GameEffects::Effects
