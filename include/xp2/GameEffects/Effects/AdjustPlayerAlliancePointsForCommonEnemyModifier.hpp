#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerAlliancePointsForCommonEnemyModifier : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23a5700
    static const char * GetTypeName();
    // XP2 declaration 0x23a5710
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2435f10
    virtual ~AdjustPlayerAlliancePointsForCommonEnemyModifier();
    // XP2 declaration 0x2584a90
    AdjustPlayerAlliancePointsForCommonEnemyModifier();
private:
    int m_AlliancePoints;  // 0x8
};

} // namespace xp2::GameEffects::Effects
