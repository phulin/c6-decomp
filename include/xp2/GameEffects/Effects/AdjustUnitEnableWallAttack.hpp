#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustUnitEnableWallAttack : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x2356e00
    static const char * GetTypeName();
    // XP2 declaration 0x2356e10
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432e00
    virtual ~AdjustUnitEnableWallAttack();
    // XP2 declaration 0x24b5760
    AdjustUnitEnableWallAttack();
private:
    int m_Enable;  // 0x8
};

} // namespace xp2::GameEffects::Effects
