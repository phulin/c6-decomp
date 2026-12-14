#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustCityCorpsArmyProduction : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x23463a0
    static const char * GetTypeName();
    // XP2 declaration 0x23463b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431210
    // XP2 declaration 0x2431240
    virtual ~AdjustCityCorpsArmyProduction();
    // XP2 declaration 0x2472220
    AdjustCityCorpsArmyProduction();
private:
    int m_amount;  // 0x8
    xp2::Type<"std::__1::string"> m_UnitDomain;  // 0x10
};

} // namespace xp2::GameEffects::Effects
