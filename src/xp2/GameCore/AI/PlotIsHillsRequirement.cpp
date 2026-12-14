#include "xp2/GameCore/AI/PlotIsHillsRequirement.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20f11a0
xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> PlotIsHillsRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
    /* XP2 assembly
    0x20f11a0: xor    eax,eax
    0x20f11a2: ret
    */
    xp2::unimplemented(0x20f11a0);
}

// XP2 pending 0x20f11b0
bool PlotIsHillsRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> data, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20f11b0: mov    rdi,QWORD PTR [rsi+0x88]
    0x20f11b7: test   rdi,rdi
    0x20f11ba: je     20f11c1
    0x20f11bc: jmp    1fb92f0 <GameCore::Map::Plot::Instance::IsHills() const@plt>
    0x20f11c1: xor    eax,eax
    0x20f11c3: ret
    */
    xp2::unimplemented(0x20f11b0);
}

} // namespace xp2::GameCore::AI
