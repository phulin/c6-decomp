#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class PlayerSendOutGoldToEmergenciesOfType : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23dd6a0
    static const char * GetTypeName();
    // XP2 declaration 0x23dd6b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2438c40
    virtual ~PlayerSendOutGoldToEmergenciesOfType();
    // XP2 declaration 0x26211b0
    PlayerSendOutGoldToEmergenciesOfType();
private:
    GameCore::FixedPoint m_xAmount;  // 0x8
    GameCore::EmergencyTypes m_eEmergency;  // 0xc
};

} // namespace xp2::GameEffects::Effects
