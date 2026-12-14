#include "xp2/GameCore/AI/PlotAdjacentToWonderRequirement.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20ee1f0
xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> PlotAdjacentToWonderRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
    /* XP2 assembly
    0x20ee1f0: xor    eax,eax
    0x20ee1f2: ret
    */
    xp2::unimplemented(0x20ee1f0);
}

// XP2 pending 0x20ee200
bool PlotAdjacentToWonderRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> data, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20ee200: push   r15
    0x20ee202: push   r14
    0x20ee204: push   r12
    0x20ee206: push   rbx
    0x20ee207: sub    rsp,0x48
    0x20ee20b: mov    r14,rcx
    0x20ee20e: mov    rbx,rsi
    0x20ee211: cmp    QWORD PTR [rbx+0x88],0x0
    0x20ee219: je     20ee26b
    0x20ee21b: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x20ee220: mov    r15,rax
    0x20ee223: mov    BYTE PTR [rsp+0xf],0x0
    0x20ee228: mov    rbx,QWORD PTR [rbx+0x88]
    0x20ee22f: lea    r12,[rsp+0x10]
    0x20ee234: lea    rsi,[rsp+0xf]
    0x20ee239: mov    rdi,r12
    0x20ee23c: mov    rdx,r14
    0x20ee23f: call   20ee290 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::function<GameCore::AI::PlotAdjacentToWonderRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis&, GameCore::AI::GameRequirementAnalysis::AnalysisData const*, Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >&) const::$_8, void>(GameCore::AI::PlotAdjacentToWonderRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis&, GameCore::AI::GameRequirementAnalysis::AnalysisData const*, Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >&) const::$_8)>
    0x20ee244: mov    edx,0x1
    0x20ee249: mov    rdi,r15
    0x20ee24c: mov    rsi,rbx
    0x20ee24f: mov    rcx,r12
    0x20ee252: call   1e8b0a0 <GameCore::Map::IInstance::IterateRing(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<void (GameCore::Map::Plot::Instance const*)>) const@plt>
    0x20ee257: lea    rdi,[rsp+0x10]
    0x20ee25c: call   1f04790 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x20ee261: cmp    BYTE PTR [rsp+0xf],0x0
    0x20ee266: setne  al
    0x20ee269: jmp    20ee26d
    0x20ee26b: xor    eax,eax
    0x20ee26d: add    rsp,0x48
    0x20ee271: pop    rbx
    0x20ee272: pop    r12
    0x20ee274: pop    r14
    0x20ee276: pop    r15
    0x20ee278: ret
    0x20ee279: mov    rbx,rax
    0x20ee27c: lea    rdi,[rsp+0x10]
    0x20ee281: call   1f04790 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x20ee286: mov    rdi,rbx
    0x20ee289: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x20ee200);
}

} // namespace xp2::GameCore::AI
