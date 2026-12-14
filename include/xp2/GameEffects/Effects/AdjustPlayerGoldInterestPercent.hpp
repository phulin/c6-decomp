#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerGoldInterestPercent : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x234ea80
    static const char * GetTypeName();
    // XP2 declaration 0x234ea90
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24320e0
    virtual ~AdjustPlayerGoldInterestPercent();
    // XP2 declaration 0x24961f0
    AdjustPlayerGoldInterestPercent();
private:
    GameCore::FixedPoint m_Percent;  // 0x8
};

} // namespace xp2::GameEffects::Effects
