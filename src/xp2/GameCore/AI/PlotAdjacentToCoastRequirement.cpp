#include "xp2/GameCore/AI/PlotAdjacentToCoastRequirement.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20eda20
xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> PlotAdjacentToCoastRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
    /* XP2 assembly
    0x20eda20: xor    eax,eax
    0x20eda22: ret
    */
    xp2::unimplemented(0x20eda20);
}

// XP2 pending 0x20eda30
bool PlotAdjacentToCoastRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> data, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20eda30: push   r15
    0x20eda32: push   r14
    0x20eda34: push   rbx
    0x20eda35: sub    rsp,0x40
    0x20eda39: mov    rbx,rsi
    0x20eda3c: cmp    QWORD PTR [rbx+0x88],0x0
    0x20eda44: je     20eda92
    0x20eda46: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x20eda4b: mov    r14,rax
    0x20eda4e: mov    BYTE PTR [rsp+0xf],0x0
    0x20eda53: mov    rbx,QWORD PTR [rbx+0x88]
    0x20eda5a: lea    r15,[rsp+0x10]
    0x20eda5f: lea    rsi,[rsp+0xf]
    0x20eda64: mov    rdi,r15
    0x20eda67: call   20edac0 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::function<GameCore::AI::PlotAdjacentToCoastRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis&, GameCore::AI::GameRequirementAnalysis::AnalysisData const*, Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >&) const::$_2, void>(GameCore::AI::PlotAdjacentToCoastRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis&, GameCore::AI::GameRequirementAnalysis::AnalysisData const*, Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >&) const::$_2)>
    0x20eda6c: mov    edx,0x1
    0x20eda71: mov    rdi,r14
    0x20eda74: mov    rsi,rbx
    0x20eda77: mov    rcx,r15
    0x20eda7a: call   1e8b0a0 <GameCore::Map::IInstance::IterateRing(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<void (GameCore::Map::Plot::Instance const*)>) const@plt>
    0x20eda7f: lea    rdi,[rsp+0x10]
    0x20eda84: call   1f04790 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x20eda89: cmp    BYTE PTR [rsp+0xf],0x0
    0x20eda8e: mov    al,0x1
    0x20eda90: jne    20eda94
    0x20eda92: xor    eax,eax
    0x20eda94: add    rsp,0x40
    0x20eda98: pop    rbx
    0x20eda99: pop    r14
    0x20eda9b: pop    r15
    0x20eda9d: ret
    0x20eda9e: mov    rbx,rax
    0x20edaa1: lea    rdi,[rsp+0x10]
    0x20edaa6: call   1f04790 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x20edaab: mov    rdi,rbx
    0x20edaae: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x20eda30);
}

} // namespace xp2::GameCore::AI
