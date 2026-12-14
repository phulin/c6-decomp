#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerSendTradeRouteFavorByBonusType : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23d4ee0
    static const char * GetTypeName();
    // XP2 declaration 0x23d4ef0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2438020
    virtual ~AdjustPlayerSendTradeRouteFavorByBonusType();
    // XP2 declaration 0x2604c40
    AdjustPlayerSendTradeRouteFavorByBonusType();
private:
    GameCore::MinorCivBonusTypes m_eMinorCivType;  // 0x8
    int m_iAmount;  // 0xc
};

} // namespace xp2::GameEffects::Effects
