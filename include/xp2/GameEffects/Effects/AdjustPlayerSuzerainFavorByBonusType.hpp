#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerSuzerainFavorByBonusType : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23d5190
    static const char * GetTypeName();
    // XP2 declaration 0x23d51a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2438080
    virtual ~AdjustPlayerSuzerainFavorByBonusType();
    // XP2 declaration 0x2605c40
    AdjustPlayerSuzerainFavorByBonusType();
private:
    GameCore::MinorCivBonusTypes m_eMinorCivType;  // 0x8
    int m_iAmount;  // 0xc
};

} // namespace xp2::GameEffects::Effects
