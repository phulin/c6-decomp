#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustUnitDiploVizCombatModifier : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x23a9200
    static const char * GetTypeName();
    // XP2 declaration 0x23a9210
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2436500
    virtual ~AdjustUnitDiploVizCombatModifier();
    // XP2 declaration 0x2594320
    AdjustUnitDiploVizCombatModifier();
private:
    int m_iAmount;  // 0x8
    bool m_bDeltaWithOpponent;  // 0xc
};

} // namespace xp2::GameEffects::Effects
