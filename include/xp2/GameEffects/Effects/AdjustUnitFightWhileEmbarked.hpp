#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustUnitFightWhileEmbarked : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x23d7e50
    static const char * GetTypeName();
    // XP2 declaration 0x23d7e60
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2438590
    virtual ~AdjustUnitFightWhileEmbarked();
    // XP2 declaration 0x2612de0
    AdjustUnitFightWhileEmbarked();
private:
    int m_bCanFight;  // 0x8
};

} // namespace xp2::GameEffects::Effects
