#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustUnitAttackAndMove : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x2355330
    static const char * GetTypeName();
    // XP2 declaration 0x2355340
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432b90
    virtual ~AdjustUnitAttackAndMove();
    // XP2 declaration 0x24b0680
    AdjustUnitAttackAndMove();
private:
    bool m_CanMove;  // 0x8
};

} // namespace xp2::GameEffects::Effects
