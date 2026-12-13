#pragma once

#if 0 // XP2 scaffold
// GameEffects::CreateRequirementResult
namespace GameEffects {
struct CreateRequirementResult {
public:
    // XP2 declaration 0x2338c60
    CreateRequirementResult(GameEffects::CreateRequirementResultCode code);
    // XP2 declaration 0x2338c70
    CreateRequirementResult(GameEffects::CreateRequirementResultCode code, GameEffects::RequirementReference requirement);
    GameEffects::CreateRequirementResultCode Code;  // offset 0x0
    GameEffects::RequirementReference Requirement;  // offset 0x8
};
}
#endif // XP2 scaffold
