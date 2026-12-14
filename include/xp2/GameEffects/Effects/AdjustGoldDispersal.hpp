#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustGoldDispersal : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x234cd20
    static const char * GetTypeName();
    // XP2 declaration 0x234cd30
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431da0
    virtual ~AdjustGoldDispersal();
    // XP2 declaration 0x248d580
    AdjustGoldDispersal();
private:
    GameCore::ImprovementTypes m_improvement;  // 0x8
    int m_amount;  // 0xc
};

} // namespace xp2::GameEffects::Effects
