#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerAlliancePointsForTradeModifier : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23a58c0
    static const char * GetTypeName();
    // XP2 declaration 0x23a58d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2435f50
    virtual ~AdjustPlayerAlliancePointsForTradeModifier();
    // XP2 declaration 0x2585550
    AdjustPlayerAlliancePointsForTradeModifier();
private:
    int m_AlliancePoints;  // 0x8
};

} // namespace xp2::GameEffects::Effects
