#include "xp2/GameCore/AI/OpponentIsDistrictRequirement.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20efa70
xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> OpponentIsDistrictRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
    /* XP2 assembly
    0x20efa70: xor    eax,eax
    0x20efa72: ret
    */
    xp2::unimplemented(0x20efa70);
}

// XP2 pending 0x20efa80
bool OpponentIsDistrictRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> data, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20efa80: cmp    QWORD PTR [rsi+0x78],0x0
    0x20efa85: setne  al
    0x20efa88: ret
    */
    xp2::unimplemented(0x20efa80);
}

} // namespace xp2::GameCore::AI
