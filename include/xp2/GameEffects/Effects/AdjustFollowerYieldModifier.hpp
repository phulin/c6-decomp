#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustFollowerYieldModifier : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x234c3e0
    static const char * GetTypeName();
    // XP2 declaration 0x234c3f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431c80
    virtual ~AdjustFollowerYieldModifier();
    // XP2 declaration 0x248a500
    AdjustFollowerYieldModifier();
private:
    GameCore::YieldTypes m_Yield;  // 0x8
    int m_Amount;  // 0xc
};

} // namespace xp2::GameEffects::Effects
