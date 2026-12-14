#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class PlayerAdjustYieldFromDelegations : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x2370350
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2434c40
    virtual ~PlayerAdjustYieldFromDelegations();
    // XP2 declaration 0x24f7690
    PlayerAdjustYieldFromDelegations();
private:
    GameCore::YieldTypes m_Yield;  // 0x8
    int m_Amount;  // 0xc
};

} // namespace xp2::GameEffects::Effects
