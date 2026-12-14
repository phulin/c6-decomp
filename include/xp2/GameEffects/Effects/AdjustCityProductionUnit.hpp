#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustCityProductionUnit : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x23475d0
    static const char * GetTypeName();
    // XP2 declaration 0x23475e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431400
    virtual ~AdjustCityProductionUnit();
    // XP2 declaration 0x2476da0
    AdjustCityProductionUnit();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
