#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerPostPillageLoyalty : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23a7d20
    static const char * GetTypeName();
    // XP2 declaration 0x23a7d30
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2436330
    virtual ~AdjustPlayerPostPillageLoyalty();
    // XP2 declaration 0x258fc30
    AdjustPlayerPostPillageLoyalty();
private:
    int m_iDelta;  // 0x8
    bool m_bAffectLocal;  // 0xc
};

} // namespace xp2::GameEffects::Effects
