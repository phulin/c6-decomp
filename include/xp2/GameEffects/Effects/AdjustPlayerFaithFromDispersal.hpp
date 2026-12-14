#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerFaithFromDispersal : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x234e690
    static const char * GetTypeName();
    // XP2 declaration 0x234e6a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432060
    virtual ~AdjustPlayerFaithFromDispersal();
    // XP2 declaration 0x2494c40
    AdjustPlayerFaithFromDispersal();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
