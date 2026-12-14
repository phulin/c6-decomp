#include "xp2/GameCore/AI/PlotHasImprovement.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20f0ab0
xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> PlotHasImprovement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
    /* XP2 assembly
    0x20f0ab0: xor    eax,eax
    0x20f0ab2: ret
    */
    xp2::unimplemented(0x20f0ab0);
}

// XP2 pending 0x20f0ac0
bool PlotHasImprovement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> data, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20f0ac0: push   rbp
    0x20f0ac1: push   r15
    0x20f0ac3: push   r14
    0x20f0ac5: push   r13
    0x20f0ac7: push   r12
    0x20f0ac9: push   rbx
    0x20f0aca: push   rax
    0x20f0acb: mov    r15,rcx
    0x20f0ace: mov    r14,rsi
    0x20f0ad1: mov    rdi,QWORD PTR [r14+0x88]
    0x20f0ad8: test   rdi,rdi
    0x20f0adb: je     20f0b51
    0x20f0add: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x20f0ae2: mov    ebp,eax
    0x20f0ae4: mov    rdi,r15
    0x20f0ae7: call   1f1c620 <Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x20f0aec: mov    rbx,rax
    0x20f0aef: mov    rdi,r15
    0x20f0af2: call   1f1cc50 <Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x20f0af7: mov    r12,rax
    0x20f0afa: mov    DWORD PTR [rsp],ebp
    0x20f0afd: cmp    rbx,r12
    0x20f0b00: je     20f0b28
    0x20f0b02: mov    r13,rsp
    0x20f0b05: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20f0b10: mov    rdi,r13
    0x20f0b13: mov    rsi,rbx
    0x20f0b16: call   20f2ff0 <GameCore::AI::PlotHasImprovement::MeetsRequirement(GameCore::AI::GameModifierAnalysis&, GameCore::AI::GameRequirementAnalysis::AnalysisData const*, Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >&) const::$_16::operator()(GameCore::AI::AiMapChange const&) const>
    0x20f0b1b: test   al,al
    0x20f0b1d: jne    20f0b28
    0x20f0b1f: add    rbx,0x18
    0x20f0b23: cmp    r12,rbx
    0x20f0b26: jne    20f0b10
    0x20f0b28: mov    rdi,r15
    0x20f0b2b: call   1f1cc50 <Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x20f0b30: cmp    rbx,rax
    0x20f0b33: je     20f0b3d
    0x20f0b35: mov    al,0x1
    0x20f0b37: cmp    DWORD PTR [rbx+0x14],0xffffffff
    0x20f0b3b: jne    20f0b53
    0x20f0b3d: mov    rdi,QWORD PTR [r14+0x88]
    0x20f0b44: call   1fb8ff8 <GameCore::Map::Plot::Instance::GetImprovementType() const@plt>
    0x20f0b49: cmp    eax,0xffffffff
    0x20f0b4c: setne  al
    0x20f0b4f: jmp    20f0b53
    0x20f0b51: xor    eax,eax
    0x20f0b53: add    rsp,0x8
    0x20f0b57: pop    rbx
    0x20f0b58: pop    r12
    0x20f0b5a: pop    r13
    0x20f0b5c: pop    r14
    0x20f0b5e: pop    r15
    0x20f0b60: pop    rbp
    0x20f0b61: ret
    */
    xp2::unimplemented(0x20f0ac0);
}

} // namespace xp2::GameCore::AI
