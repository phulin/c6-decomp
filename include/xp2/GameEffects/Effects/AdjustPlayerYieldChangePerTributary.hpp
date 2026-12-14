#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerYieldChangePerTributary : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23527f0
    static const char * GetTypeName();
    // XP2 declaration 0x2352800
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432700
    virtual ~AdjustPlayerYieldChangePerTributary();
    // XP2 declaration 0x24a5610
    AdjustPlayerYieldChangePerTributary();
private:
    GameCore::YieldTypes m_Yield;  // 0x8
    int m_Amount;  // 0xc
};

} // namespace xp2::GameEffects::Effects
