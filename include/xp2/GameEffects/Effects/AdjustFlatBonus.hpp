#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustFlatBonus : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x234c290
    static const char * GetTypeName();
    // XP2 declaration 0x234c2a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431c50
    virtual ~AdjustFlatBonus();
    // XP2 declaration 0x2489fa0
    AdjustFlatBonus();
private:
    int m_iAmount;  // 0x8
    GameCore::GovernmentBonusTypes m_eBonus;  // 0xc
};

} // namespace xp2::GameEffects::Effects
