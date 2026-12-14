#include "xp2/GameCore/AI/IsNotMetRequirement.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20f3850
xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> IsNotMetRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
    /* XP2 assembly
    0x20f3850: xor    eax,eax
    0x20f3852: ret
    */
    xp2::unimplemented(0x20f3850);
}

// XP2 pending 0x20f3860
bool IsNotMetRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> data, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20f3860: xor    eax,eax
    0x20f3862: ret
    */
    xp2::unimplemented(0x20f3860);
}

} // namespace xp2::GameCore::AI
