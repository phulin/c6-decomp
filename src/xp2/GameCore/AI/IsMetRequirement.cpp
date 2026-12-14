#include "xp2/GameCore/AI/IsMetRequirement.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20f3830
xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> IsMetRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
    /* XP2 assembly
    0x20f3830: xor    eax,eax
    0x20f3832: ret
    */
    xp2::unimplemented(0x20f3830);
}

// XP2 pending 0x20f3840
bool IsMetRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> data, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20f3840: mov    al,0x1
    0x20f3842: ret
    */
    xp2::unimplemented(0x20f3840);
}

} // namespace xp2::GameCore::AI
