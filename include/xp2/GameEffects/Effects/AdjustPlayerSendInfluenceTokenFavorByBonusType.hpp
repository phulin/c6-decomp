#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerSendInfluenceTokenFavorByBonusType : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23d4d90
    static const char * GetTypeName();
    // XP2 declaration 0x23d4da0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2438000
    virtual ~AdjustPlayerSendInfluenceTokenFavorByBonusType();
    // XP2 declaration 0x26046c0
    AdjustPlayerSendInfluenceTokenFavorByBonusType();
private:
    GameCore::MinorCivBonusTypes m_eMinorCivType;  // 0x8
    int m_iAmount;  // 0xc
};

} // namespace xp2::GameEffects::Effects
