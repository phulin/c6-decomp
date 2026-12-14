#include "xp2/GameCore/AI/PlotIsCoastRequirement.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20f1170
xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> PlotIsCoastRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
    /* XP2 assembly
    0x20f1170: xor    eax,eax
    0x20f1172: ret
    */
    xp2::unimplemented(0x20f1170);
}

// XP2 pending 0x20f1180
bool PlotIsCoastRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> data, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20f1180: mov    rdi,QWORD PTR [rsi+0x88]
    0x20f1187: test   rdi,rdi
    0x20f118a: je     20f1191
    0x20f118c: jmp    1fb8c80 <GameCore::Map::Plot::Instance::IsShallowWater() const@plt>
    0x20f1191: xor    eax,eax
    0x20f1193: ret
    */
    xp2::unimplemented(0x20f1180);
}

} // namespace xp2::GameCore::AI
