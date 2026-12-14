#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustGreatPersonPatronageDiscountPercent : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x234d0a0
    static const char * GetTypeName();
    // XP2 declaration 0x234d0b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431e00
    virtual ~AdjustGreatPersonPatronageDiscountPercent();
    // XP2 declaration 0x248e5a0
    AdjustGreatPersonPatronageDiscountPercent();
private:
    GameCore::YieldTypes m_YieldType;  // 0x8
    int m_Amount;  // 0xc
};

} // namespace xp2::GameEffects::Effects
