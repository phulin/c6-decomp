#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustAllDistrictProductionModifier : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x2344910
    static const char * GetTypeName();
    // XP2 declaration 0x2344920
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2430fb0
    virtual ~AdjustAllDistrictProductionModifier();
    // XP2 declaration 0x246cb10
    AdjustAllDistrictProductionModifier();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
