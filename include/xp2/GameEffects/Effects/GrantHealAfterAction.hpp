#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class GrantHealAfterAction : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x236b9a0
    static const char * GetTypeName();
    // XP2 declaration 0x236b9b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2434630
    virtual ~GrantHealAfterAction();
    // XP2 declaration 0x24e8c50
    GrantHealAfterAction();
};

} // namespace xp2::GameEffects::Effects
