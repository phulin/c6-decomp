#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustUnitJumpAbility : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x23d8210
    static const char * GetTypeName();
    // XP2 declaration 0x23d8220
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2438610
    virtual ~AdjustUnitJumpAbility();
    // XP2 declaration 0x2614360
    AdjustUnitJumpAbility();
private:
    int m_iJumpRange;  // 0x8
};

} // namespace xp2::GameEffects::Effects
