#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class GrantAbility : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x2369910
    static const char * GetTypeName();
    // XP2 declaration 0x2369920
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2434330
    virtual ~GrantAbility();
    // XP2 declaration 0x24e19a0
    GrantAbility();
private:
    GameCore::UnitAbilityTypes m_Ability;  // 0x8
};

} // namespace xp2::GameEffects::Effects
