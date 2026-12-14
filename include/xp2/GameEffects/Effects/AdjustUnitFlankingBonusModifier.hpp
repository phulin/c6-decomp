#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustUnitFlankingBonusModifier : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x2357750
    static const char * GetTypeName();
    // XP2 declaration 0x2357760
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432f90
    virtual ~AdjustUnitFlankingBonusModifier();
    // XP2 declaration 0x24b9270
    AdjustUnitFlankingBonusModifier();
private:
    int m_Percent;  // 0x8
};

} // namespace xp2::GameEffects::Effects
