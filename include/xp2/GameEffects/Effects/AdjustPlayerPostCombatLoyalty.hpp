#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerPostCombatLoyalty : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23a7a90
    static const char * GetTypeName();
    // XP2 declaration 0x23a7aa0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2436310
    virtual ~AdjustPlayerPostCombatLoyalty();
    // XP2 declaration 0x258f6d0
    AdjustPlayerPostCombatLoyalty();
private:
    int m_iDelta;  // 0x8
    bool m_bAffectLocal;  // 0xc
    int m_iAdditionalGoldenAge;  // 0x10
};

} // namespace xp2::GameEffects::Effects
