#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerLoyaltyMartialLawModifier : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23a79b0
    static const char * GetTypeName();
    // XP2 declaration 0x23a79c0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24362f0
    virtual ~AdjustPlayerLoyaltyMartialLawModifier();
    // XP2 declaration 0x258f170
    AdjustPlayerLoyaltyMartialLawModifier();
private:
    int m_iDelta;  // 0x8
};

} // namespace xp2::GameEffects::Effects
