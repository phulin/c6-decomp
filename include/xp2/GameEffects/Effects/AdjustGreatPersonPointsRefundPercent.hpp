#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustGreatPersonPointsRefundPercent : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x234d460
    static const char * GetTypeName();
    // XP2 declaration 0x234d470
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431e60
    virtual ~AdjustGreatPersonPointsRefundPercent();
    // XP2 declaration 0x248f600
    AdjustGreatPersonPointsRefundPercent();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
