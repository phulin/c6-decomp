#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustUnitAntiAirStrength : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x23d77b0
    static const char * GetTypeName();
    // XP2 declaration 0x23d77c0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2438480
    virtual ~AdjustUnitAntiAirStrength();
    // XP2 declaration 0x2610840
    AdjustUnitAntiAirStrength();
private:
    int m_iAmount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
