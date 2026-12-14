#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustUnitCannotAttack : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x2355b10
    static const char * GetTypeName();
    // XP2 declaration 0x2355b20
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432ca0
    virtual ~AdjustUnitCannotAttack();
    // XP2 declaration 0x24b2c20
    AdjustUnitCannotAttack();
private:
    bool m_Disable;  // 0x8
};

} // namespace xp2::GameEffects::Effects
