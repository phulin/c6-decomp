#pragma once

#include "xp2/types.hpp"

namespace xp2::GameEffects {

class RequirementSetParameters {
public:
    // XP2 declaration 0x241e130
    RequirementSetParameters(GameEffects::Instance & gameEffects, GameEffects::RequirementSetDefinitionReference definition, GameEffects::ModifierObjectReference context, GameEffects::ModifierObjectReference subject);
    // XP2 declaration 0x241e170
    ~RequirementSetParameters();
private:
    xp2::Type<"GameEffects::Instance &"> GameEffects;  // 0x0
    GameEffects::RequirementSetDefinitionReference Definition;  // 0x8
    GameEffects::ModifierObjectReference Context;  // 0x18
    GameEffects::ModifierObjectReference Subject;  // 0x28
};

} // namespace xp2::GameEffects
