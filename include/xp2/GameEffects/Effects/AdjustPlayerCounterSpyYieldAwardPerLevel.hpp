#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerCounterSpyYieldAwardPerLevel : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x234e360
    static const char * GetTypeName();
    // XP2 declaration 0x234e370
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432000
    virtual ~AdjustPlayerCounterSpyYieldAwardPerLevel();
    // XP2 declaration 0x2493c20
    AdjustPlayerCounterSpyYieldAwardPerLevel();
private:
    GameCore::YieldTypes m_Yield;  // 0x8
    int m_Amount;  // 0xc
    int m_PerXLevel;  // 0x10
};

} // namespace xp2::GameEffects::Effects
