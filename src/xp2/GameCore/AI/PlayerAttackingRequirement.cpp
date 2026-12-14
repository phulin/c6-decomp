#include "xp2/GameCore/AI/PlayerAttackingRequirement.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20effe0
xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> PlayerAttackingRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
    /* XP2 assembly
    0x20effe0: xor    eax,eax
    0x20effe2: ret
    */
    xp2::unimplemented(0x20effe0);
}

// XP2 pending 0x20efff0
bool PlayerAttackingRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> data, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20efff0: mov    al,0x1
    0x20efff2: ret
    */
    xp2::unimplemented(0x20efff0);
}

} // namespace xp2::GameCore::AI
