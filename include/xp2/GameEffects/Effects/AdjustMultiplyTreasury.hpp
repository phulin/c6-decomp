#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustMultiplyTreasury : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x234dc20
    static const char * GetTypeName();
    // XP2 declaration 0x234dc30
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431f20
    virtual ~AdjustMultiplyTreasury();
    // XP2 declaration 0x2491670
    AdjustMultiplyTreasury();
private:
    GameCore::FixedPoint m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
