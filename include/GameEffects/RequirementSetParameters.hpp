#pragma once

#include "xp2/types.hpp"

namespace GameEffects {

class RequirementSetParameters {
public:
    RequirementSetParameters(GameEffects::Instance& gameEffects,
                             GameEffects::RequirementSetDefinitionReference definition,
                             GameEffects::ModifierObjectReference context,
                             GameEffects::ModifierObjectReference subject);
    ~RequirementSetParameters();

    GameEffects::Instance& GameEffects;
    GameEffects::RequirementSetDefinitionReference Definition;
    GameEffects::ModifierObjectReference Context;
    GameEffects::ModifierObjectReference Subject;
};

} // namespace GameEffects
