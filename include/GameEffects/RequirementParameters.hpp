#pragma once

#include "xp2/types.hpp"

namespace GameEffects {

class RequirementParameters {
public:
    RequirementParameters(GameEffects::Instance& gameEffects,
                          GameEffects::RequirementDefinitionReference definition,
                          GameEffects::ModifierObjectReference context,
                          GameEffects::ModifierObjectReference subject);
    ~RequirementParameters();

    GameEffects::Instance& GameEffects;
    GameEffects::RequirementDefinitionReference Definition;
    GameEffects::ModifierObjectReference Context;
    GameEffects::ModifierObjectReference Subject;
};

} // namespace GameEffects
