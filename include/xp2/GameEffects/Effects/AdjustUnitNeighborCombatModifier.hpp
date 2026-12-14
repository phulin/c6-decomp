#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustUnitNeighborCombatModifier : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x2359b50
    static const char * GetTypeName();
    // XP2 declaration 0x2359b60
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24333c0
    virtual ~AdjustUnitNeighborCombatModifier();
    // XP2 declaration 0x24c2e60
    AdjustUnitNeighborCombatModifier();
private:
    int m_iAmount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
