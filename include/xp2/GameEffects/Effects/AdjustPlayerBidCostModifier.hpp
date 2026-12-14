#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerBidCostModifier : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23d2d00
    static const char * GetTypeName();
    // XP2 declaration 0x23d2d10
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2437d00
    virtual ~AdjustPlayerBidCostModifier();
    // XP2 declaration 0x25fc9b0
    AdjustPlayerBidCostModifier();
private:
    int m_iAmount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
