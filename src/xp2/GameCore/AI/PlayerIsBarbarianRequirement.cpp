#include "xp2/GameCore/AI/PlayerIsBarbarianRequirement.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20f0040
xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> PlayerIsBarbarianRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
    /* XP2 assembly
    0x20f0040: xor    eax,eax
    0x20f0042: ret
    */
    xp2::unimplemented(0x20f0040);
}

// XP2 pending 0x20f0050
bool PlayerIsBarbarianRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> data, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20f0050: mov    rdi,QWORD PTR [rsi+0x80]
    0x20f0057: test   rdi,rdi
    0x20f005a: je     20f0061
    0x20f005c: jmp    1f6ea20 <GameCore::Player::Instance::IsBarbarian() const@plt>
    0x20f0061: xor    eax,eax
    0x20f0063: ret
    */
    xp2::unimplemented(0x20f0050);
}

} // namespace xp2::GameCore::AI
