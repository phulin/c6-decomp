#include "xp2/GameCore/AI/PlotAdjacentToLakeRequirement.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20edae0
xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> PlotAdjacentToLakeRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
    /* XP2 assembly
    0x20edae0: xor    eax,eax
    0x20edae2: ret
    */
    xp2::unimplemented(0x20edae0);
}

// XP2 pending 0x20edaf0
bool PlotAdjacentToLakeRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> data, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20edaf0: push   r15
    0x20edaf2: push   r14
    0x20edaf4: push   rbx
    0x20edaf5: sub    rsp,0x40
    0x20edaf9: mov    rbx,rsi
    0x20edafc: cmp    QWORD PTR [rbx+0x88],0x0
    0x20edb04: je     20edb52
    0x20edb06: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x20edb0b: mov    r14,rax
    0x20edb0e: mov    BYTE PTR [rsp+0xf],0x0
    0x20edb13: mov    rbx,QWORD PTR [rbx+0x88]
    0x20edb1a: lea    r15,[rsp+0x10]
    0x20edb1f: lea    rsi,[rsp+0xf]
    0x20edb24: mov    rdi,r15
    0x20edb27: call   20edb80 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::function<GameCore::AI::PlotAdjacentToLakeRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis&, GameCore::AI::GameRequirementAnalysis::AnalysisData const*, Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >&) const::$_3, void>(GameCore::AI::PlotAdjacentToLakeRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis&, GameCore::AI::GameRequirementAnalysis::AnalysisData const*, Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >&) const::$_3)>
    0x20edb2c: mov    edx,0x1
    0x20edb31: mov    rdi,r14
    0x20edb34: mov    rsi,rbx
    0x20edb37: mov    rcx,r15
    0x20edb3a: call   1e8b0a0 <GameCore::Map::IInstance::IterateRing(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<void (GameCore::Map::Plot::Instance const*)>) const@plt>
    0x20edb3f: lea    rdi,[rsp+0x10]
    0x20edb44: call   1f04790 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x20edb49: cmp    BYTE PTR [rsp+0xf],0x0
    0x20edb4e: mov    al,0x1
    0x20edb50: jne    20edb54
    0x20edb52: xor    eax,eax
    0x20edb54: add    rsp,0x40
    0x20edb58: pop    rbx
    0x20edb59: pop    r14
    0x20edb5b: pop    r15
    0x20edb5d: ret
    0x20edb5e: mov    rbx,rax
    0x20edb61: lea    rdi,[rsp+0x10]
    0x20edb66: call   1f04790 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x20edb6b: mov    rdi,rbx
    0x20edb6e: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x20edaf0);
}

} // namespace xp2::GameCore::AI
