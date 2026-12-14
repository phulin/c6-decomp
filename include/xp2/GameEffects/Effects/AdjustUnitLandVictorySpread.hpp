#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustUnitLandVictorySpread : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x2359460
    static const char * GetTypeName();
    // XP2 declaration 0x2359470
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2433290
    virtual ~AdjustUnitLandVictorySpread();
    // XP2 declaration 0x24c0360
    AdjustUnitLandVictorySpread();
private:
    bool m_bLandVictorySpread;  // 0x8
};

} // namespace xp2::GameEffects::Effects
