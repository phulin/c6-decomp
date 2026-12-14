#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class PlayerAdjustYieldFromEmbassies : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x2370470
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2434c60
    virtual ~PlayerAdjustYieldFromEmbassies();
    // XP2 declaration 0x24f7bf0
    PlayerAdjustYieldFromEmbassies();
private:
    GameCore::YieldTypes m_Yield;  // 0x8
    int m_Amount;  // 0xc
};

} // namespace xp2::GameEffects::Effects
