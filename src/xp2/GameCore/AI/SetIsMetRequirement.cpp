#include "xp2/GameCore/AI/SetIsMetRequirement.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20f3890
xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> SetIsMetRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
    /* XP2 assembly
    0x20f3890: xor    eax,eax
    0x20f3892: ret
    */
    xp2::unimplemented(0x20f3890);
}

// XP2 pending 0x20f38a0
bool SetIsMetRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> data, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20f38a0: mov    al,0x1
    0x20f38a2: ret
    */
    xp2::unimplemented(0x20f38a0);
}

} // namespace xp2::GameCore::AI
