#pragma once

#include "Libraries.hpp"

#include "GameEffects/CreateRequirementResultCode.hpp"
#include "GameEffects/RequirementReference.hpp"

namespace GameEffects {

struct CreateRequirementResult {
    GameEffects::CreateRequirementResultCode Code;
    GameEffects::RequirementReference Requirement;
    // XP2 declaration 0x2338c60
    CreateRequirementResult(GameEffects::CreateRequirementResultCode code);
    // XP2 declaration 0x2338c70
    CreateRequirementResult(GameEffects::CreateRequirementResultCode code, GameEffects::RequirementReference requirement);
};

} // namespace GameEffects
