#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerTargetCitySpyYieldPercent : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x2350990
    static const char * GetTypeName();
    // XP2 declaration 0x23509a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24323f0
    virtual ~AdjustPlayerTargetCitySpyYieldPercent();
    // XP2 declaration 0x249d560
    AdjustPlayerTargetCitySpyYieldPercent();
private:
    GameCore::YieldTypes m_Yield;  // 0x8
    int m_Percent;  // 0xc
};

} // namespace xp2::GameEffects::Effects
