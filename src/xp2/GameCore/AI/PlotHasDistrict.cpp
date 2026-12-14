#include "xp2/GameCore/AI/PlotHasDistrict.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20f09f0
xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> PlotHasDistrict::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
    /* XP2 assembly
    0x20f09f0: xor    eax,eax
    0x20f09f2: ret
    */
    xp2::unimplemented(0x20f09f0);
}

// XP2 pending 0x20f0a00
bool PlotHasDistrict::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> data, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20f0a00: push   rbp
    0x20f0a01: push   r15
    0x20f0a03: push   r14
    0x20f0a05: push   r13
    0x20f0a07: push   r12
    0x20f0a09: push   rbx
    0x20f0a0a: push   rax
    0x20f0a0b: mov    r15,rcx
    0x20f0a0e: mov    r14,rsi
    0x20f0a11: mov    rdi,QWORD PTR [r14+0x88]
    0x20f0a18: test   rdi,rdi
    0x20f0a1b: je     20f0a9a
    0x20f0a1d: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x20f0a22: mov    ebp,eax
    0x20f0a24: mov    rdi,r15
    0x20f0a27: call   1f1c620 <Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x20f0a2c: mov    rbx,rax
    0x20f0a2f: mov    rdi,r15
    0x20f0a32: call   1f1cc50 <Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x20f0a37: mov    r12,rax
    0x20f0a3a: mov    DWORD PTR [rsp],ebp
    0x20f0a3d: cmp    rbx,r12
    0x20f0a40: je     20f0a68
    0x20f0a42: mov    r13,rsp
    0x20f0a45: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20f0a50: mov    rdi,r13
    0x20f0a53: mov    rsi,rbx
    0x20f0a56: call   20f2fe0 <GameCore::AI::PlotHasDistrict::MeetsRequirement(GameCore::AI::GameModifierAnalysis&, GameCore::AI::GameRequirementAnalysis::AnalysisData const*, Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >&) const::$_15::operator()(GameCore::AI::AiMapChange const&) const>
    0x20f0a5b: test   al,al
    0x20f0a5d: jne    20f0a68
    0x20f0a5f: add    rbx,0x18
    0x20f0a63: cmp    r12,rbx
    0x20f0a66: jne    20f0a50
    0x20f0a68: mov    rdi,r15
    0x20f0a6b: call   1f1cc50 <Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x20f0a70: cmp    rbx,rax
    0x20f0a73: je     20f0a7d
    0x20f0a75: mov    al,0x1
    0x20f0a77: cmp    DWORD PTR [rbx+0x10],0xffffffff
    0x20f0a7b: jne    20f0a9c
    0x20f0a7d: mov    rdi,QWORD PTR [r14+0x88]
    0x20f0a84: mov    rax,QWORD PTR [rdi]
    0x20f0a87: call   QWORD PTR [rax+0x38]
    0x20f0a8a: mov    rdi,rax
    0x20f0a8d: call   1f985f0 <GameCore::Map::Plot::CityAttributes::GetDistrictType() const@plt>
    0x20f0a92: cmp    eax,0xffffffff
    0x20f0a95: setne  al
    0x20f0a98: jmp    20f0a9c
    0x20f0a9a: xor    eax,eax
    0x20f0a9c: add    rsp,0x8
    0x20f0aa0: pop    rbx
    0x20f0aa1: pop    r12
    0x20f0aa3: pop    r13
    0x20f0aa5: pop    r14
    0x20f0aa7: pop    r15
    0x20f0aa9: pop    rbp
    0x20f0aaa: ret
    */
    xp2::unimplemented(0x20f0a00);
}

} // namespace xp2::GameCore::AI
