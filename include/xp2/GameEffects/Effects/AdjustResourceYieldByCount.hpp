#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustResourceYieldByCount : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x2353da0
    static const char * GetTypeName();
    // XP2 declaration 0x2353db0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432940
    virtual ~AdjustResourceYieldByCount();
    // XP2 declaration 0x24aa9c0
    AdjustResourceYieldByCount();
private:
    GameCore::YieldTypes m_Yield;  // 0x8
    int m_Amount;  // 0xc
};

} // namespace xp2::GameEffects::Effects
