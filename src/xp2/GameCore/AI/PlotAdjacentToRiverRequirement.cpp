#include "xp2/GameCore/AI/PlotAdjacentToRiverRequirement.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20ee5f0
xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> PlotAdjacentToRiverRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
    /* XP2 assembly
    0x20ee5f0: xor    eax,eax
    0x20ee5f2: ret
    */
    xp2::unimplemented(0x20ee5f0);
}

// XP2 pending 0x20ee600
bool PlotAdjacentToRiverRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> data, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20ee600: push   rax
    0x20ee601: mov    rdi,QWORD PTR [rsi+0x88]
    0x20ee608: test   rdi,rdi
    0x20ee60b: je     20ee613
    0x20ee60d: pop    rax
    0x20ee60e: jmp    1fb8de0 <GameCore::Map::Plot::Instance::IsRiver() const@plt>
    0x20ee613: mov    rdi,QWORD PTR [rsi+0x78]
    0x20ee617: test   rdi,rdi
    0x20ee61a: je     20ee628
    0x20ee61c: call   1fa72e0 <GameCore::District::Instance::GetPlot() const@plt>
    0x20ee621: test   rax,rax
    0x20ee624: jne    20ee63b
    0x20ee626: jmp    20ee644
    0x20ee628: mov    rdi,QWORD PTR [rsi+0x70]
    0x20ee62c: test   rdi,rdi
    0x20ee62f: je     20ee644
    0x20ee631: call   1f8bf40 <GameCore::City::IInstance::GetPlot() const@plt>
    0x20ee636: test   rax,rax
    0x20ee639: je     20ee644
    0x20ee63b: mov    rdi,rax
    0x20ee63e: pop    rax
    0x20ee63f: jmp    1fb8de0 <GameCore::Map::Plot::Instance::IsRiver() const@plt>
    0x20ee644: xor    eax,eax
    0x20ee646: pop    rcx
    0x20ee647: ret
    */
    xp2::unimplemented(0x20ee600);
}

} // namespace xp2::GameCore::AI
