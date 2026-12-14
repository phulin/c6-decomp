#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerPolicyFavor : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23d3fd0
    static const char * GetTypeName();
    // XP2 declaration 0x23d3fe0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2437f00
    virtual ~AdjustPlayerPolicyFavor();
    // XP2 declaration 0x2601b10
    AdjustPlayerPolicyFavor();
private:
    GameCore::PolicyTypes m_ePolicy;  // 0x8
    int m_iFavor;  // 0xc
};

} // namespace xp2::GameEffects::Effects
