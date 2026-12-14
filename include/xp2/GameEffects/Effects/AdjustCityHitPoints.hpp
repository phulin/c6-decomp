#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustCityHitPoints : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x23437e0
    static const char * GetTypeName();
    // XP2 declaration 0x23437f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2430e10
    virtual ~AdjustCityHitPoints();
    // XP2 declaration 0x24684f0
    AdjustCityHitPoints();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
