#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerSpyBonus : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x2350050
    static const char * GetTypeName();
    // XP2 declaration 0x2350060
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432350
    virtual ~AdjustPlayerSpyBonus();
    // XP2 declaration 0x249c4d0
    AdjustPlayerSpyBonus();
private:
    bool m_bOffense;  // 0x8
    int m_iAmount;  // 0xc
};

} // namespace xp2::GameEffects::Effects
