#include "xp2/GameCore/AI/AlwaysMetRequirement.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20f3810
xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> AlwaysMetRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
    /* XP2 assembly
    0x20f3810: xor    eax,eax
    0x20f3812: ret
    */
    xp2::unimplemented(0x20f3810);
}

// XP2 pending 0x20f3820
bool AlwaysMetRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> data, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20f3820: mov    al,0x1
    0x20f3822: ret
    */
    xp2::unimplemented(0x20f3820);
}

} // namespace xp2::GameCore::AI
