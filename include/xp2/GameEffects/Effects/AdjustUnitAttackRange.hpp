#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustUnitAttackRange : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x23554d0
    static const char * GetTypeName();
    // XP2 declaration 0x23554e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432bd0
    virtual ~AdjustUnitAttackRange();
    // XP2 declaration 0x24b1140
    AdjustUnitAttackRange();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
