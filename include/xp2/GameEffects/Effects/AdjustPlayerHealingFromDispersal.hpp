#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerHealingFromDispersal : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23d3c60
    static const char * GetTypeName();
    // XP2 declaration 0x23d3c70
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2437e80
    virtual ~AdjustPlayerHealingFromDispersal();
    // XP2 declaration 0x2600590
    AdjustPlayerHealingFromDispersal();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
