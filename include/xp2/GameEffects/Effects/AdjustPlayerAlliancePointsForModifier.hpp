#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerAlliancePointsForModifier : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23a57e0
    static const char * GetTypeName();
    // XP2 declaration 0x23a57f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2435f30
    virtual ~AdjustPlayerAlliancePointsForModifier();
    // XP2 declaration 0x2584ff0
    AdjustPlayerAlliancePointsForModifier();
private:
    int m_AlliancePoints;  // 0x8
};

} // namespace xp2::GameEffects::Effects
