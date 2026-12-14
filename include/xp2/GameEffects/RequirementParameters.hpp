#pragma once

#include "xp2/types.hpp"

namespace xp2::GameEffects {

class RequirementParameters {
public:
    // XP2 declaration 0x241e040
    RequirementParameters(GameEffects::Instance & gameEffects, GameEffects::RequirementDefinitionReference definition, GameEffects::ModifierObjectReference context, GameEffects::ModifierObjectReference subject);
    // XP2 declaration 0x241e080
    ~RequirementParameters();
private:
    xp2::Type<"GameEffects::Instance &"> GameEffects;  // 0x0
    GameEffects::RequirementDefinitionReference Definition;  // 0x8
    GameEffects::ModifierObjectReference Context;  // 0x18
    GameEffects::ModifierObjectReference Subject;  // 0x28
};

} // namespace xp2::GameEffects
