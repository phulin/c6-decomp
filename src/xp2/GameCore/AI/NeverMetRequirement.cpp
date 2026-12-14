#include "xp2/GameCore/AI/NeverMetRequirement.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20f3870
xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> NeverMetRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
    /* XP2 assembly
    0x20f3870: xor    eax,eax
    0x20f3872: ret
    */
    xp2::unimplemented(0x20f3870);
}

// XP2 pending 0x20f3880
bool NeverMetRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> data, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20f3880: xor    eax,eax
    0x20f3882: ret
    */
    xp2::unimplemented(0x20f3880);
}

} // namespace xp2::GameCore::AI
