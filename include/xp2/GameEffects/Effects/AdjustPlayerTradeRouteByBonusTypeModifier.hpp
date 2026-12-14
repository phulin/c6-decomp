#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerTradeRouteByBonusTypeModifier : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23d5650
    static const char * GetTypeName();
    // XP2 declaration 0x23d5660
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2438100
    virtual ~AdjustPlayerTradeRouteByBonusTypeModifier();
    // XP2 declaration 0x26071c0
    AdjustPlayerTradeRouteByBonusTypeModifier();
private:
    GameCore::MinorCivBonusTypes m_eMinorCivType;  // 0x8
    int m_iAmount;  // 0xc
};

} // namespace xp2::GameEffects::Effects
