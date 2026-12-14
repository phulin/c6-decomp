#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustUnitMoveAndAttack : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x23598d0
    static const char * GetTypeName();
    // XP2 declaration 0x23598e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2433330
    virtual ~AdjustUnitMoveAndAttack();
    // XP2 declaration 0x24c1e40
    AdjustUnitMoveAndAttack();
private:
    bool m_CanAttack;  // 0x8
};

} // namespace xp2::GameEffects::Effects
