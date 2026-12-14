#pragma once

#include "xp2/types.hpp"

namespace xp2::GameEffects {

class CreateRequirementResult {
public:
    // XP2 declaration 0x2338c60
    CreateRequirementResult(GameEffects::CreateRequirementResultCode code);
    // XP2 declaration 0x2338c70
    CreateRequirementResult(GameEffects::CreateRequirementResultCode code, GameEffects::RequirementReference requirement);
private:
    GameEffects::CreateRequirementResultCode Code;  // 0x0
    GameEffects::RequirementReference Requirement;  // 0x8
};

} // namespace xp2::GameEffects
