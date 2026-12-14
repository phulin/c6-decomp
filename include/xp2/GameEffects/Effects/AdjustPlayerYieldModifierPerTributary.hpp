#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerYieldModifierPerTributary : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x2352c70
    static const char * GetTypeName();
    // XP2 declaration 0x2352c80
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432760
    virtual ~AdjustPlayerYieldModifierPerTributary();
    // XP2 declaration 0x24a6630
    AdjustPlayerYieldModifierPerTributary();
private:
    GameCore::YieldTypes m_Yield;  // 0x8
    int m_Amount;  // 0xc
};

} // namespace xp2::GameEffects::Effects
