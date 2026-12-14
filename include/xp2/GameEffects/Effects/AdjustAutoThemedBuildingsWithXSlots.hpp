#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustAutoThemedBuildingsWithXSlots : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23cdce0
    static const char * GetTypeName();
    // XP2 declaration 0x23cdcf0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2437490
    virtual ~AdjustAutoThemedBuildingsWithXSlots();
    // XP2 declaration 0x25e6450
    AdjustAutoThemedBuildingsWithXSlots();
private:
    int m_Amount;  // 0x8
    bool m_bIsWonder;  // 0xc
};

} // namespace xp2::GameEffects::Effects
