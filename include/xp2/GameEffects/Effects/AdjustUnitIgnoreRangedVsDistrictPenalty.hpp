#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustUnitIgnoreRangedVsDistrictPenalty : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x23d7f40
    static const char * GetTypeName();
    // XP2 declaration 0x23d7f50
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24385b0
    virtual ~AdjustUnitIgnoreRangedVsDistrictPenalty();
    // XP2 declaration 0x2613340
    AdjustUnitIgnoreRangedVsDistrictPenalty();
private:
    bool m_bIgnore;  // 0x8
};

} // namespace xp2::GameEffects::Effects
