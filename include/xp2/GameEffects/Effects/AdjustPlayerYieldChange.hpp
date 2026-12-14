#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerYieldChange : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x2352520
    static const char * GetTypeName();
    // XP2 declaration 0x2352530
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24326c0
    virtual ~AdjustPlayerYieldChange();
    // XP2 declaration 0x24a4b50
    AdjustPlayerYieldChange();
private:
    GameCore::YieldTypes m_Yield;  // 0x8
    int m_Amount;  // 0xc
};

} // namespace xp2::GameEffects::Effects
