#include "xp2/GameCore/AI/AdjustNoCapResourceEffect.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20c9970
xp2::Type<"GameCore::AI::GameEffectAnalysis::AnalysisData"> * AdjustNoCapResourceEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20c9970: xor    eax,eax
    0x20c9972: ret
    */
    xp2::unimplemented(0x20c9970);
}

// XP2 pending 0x20c9980
bool AdjustNoCapResourceEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const xp2::Type<"GameCore::AI::GameEffectAnalysis::AnalysisData"> * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20c9980: push   rbp
    0x20c9981: push   r15
    0x20c9983: push   r14
    0x20c9985: push   r13
    0x20c9987: push   r12
    0x20c9989: push   rbx
    0x20c998a: sub    rsp,0x38
    0x20c998e: mov    r15,rsi
    0x20c9991: mov    rdi,QWORD PTR [r15+0x80]
    0x20c9998: test   rdi,rdi
    0x20c999b: je     20c9ad8
    0x20c99a1: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20c99a6: cmp    eax,DWORD PTR [r15+0x40]
    0x20c99aa: jne    20c9ad8
    0x20c99b0: cmp    DWORD PTR [r15+0x4c],0xffffffff
    0x20c99b5: je     20c9ad8
    0x20c99bb: mov    rdi,QWORD PTR [r15+0x80]
    0x20c99c2: call   1f32e70 <GameCore::Player::Instance::GetResources() const@plt>
    0x20c99c7: mov    esi,DWORD PTR [r15+0x4c]
    0x20c99cb: xor    edx,edx
    0x20c99cd: mov    ecx,0x1
    0x20c99d2: mov    rdi,rax
    0x20c99d5: call   1f5c170 <GameCore::Player::Resources::GetResourceAmount(GameCore::ResourceTypes, GameCore::ResourceOwnershipTypes, bool) const@plt>
    0x20c99da: cmp    eax,0x2
    0x20c99dd: jl     20c9ad8
    0x20c99e3: lea    rbx,[rsp+0x18]
    0x20c99e8: xor    esi,esi
    0x20c99ea: mov    rdi,rbx
    0x20c99ed: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c99f2: mov    rdi,QWORD PTR [r15+0x80]
    0x20c99f9: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x20c99fe: mov    rbp,rax
    0x20c9a01: mov    rdi,rbp
    0x20c9a04: call   1f00c70 <GameCore::Player::Cities::begin() const@plt>
    0x20c9a09: mov    QWORD PTR [rsp+0x10],rax
    0x20c9a0e: mov    rdi,rbp
    0x20c9a11: call   1f27f60 <GameCore::Player::Cities::end() const@plt>
    0x20c9a16: mov    QWORD PTR [rsp+0x20],rax
    0x20c9a1b: lea    rdi,[rsp+0x10]
    0x20c9a20: jmp    20c9ab5
    0x20c9a25: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20c9a30: lea    r13,[rsp+0x10]
    0x20c9a35: mov    rdi,r13
    0x20c9a38: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x20c9a3d: mov    rbp,rax
    0x20c9a40: mov    r12,QWORD PTR [r15+0x80]
    0x20c9a47: movss  xmm0,DWORD PTR [r15+0xbc]
    0x20c9a50: lea    r14,[rsp+0x28]
    0x20c9a55: mov    rdi,r14
    0x20c9a58: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20c9a5d: mov    r9d,DWORD PTR [r15+0xb4]
    0x20c9a64: mov    eax,DWORD PTR [r15+0xb8]
    0x20c9a6b: mov    DWORD PTR [rsp],eax
    0x20c9a6e: mov    ecx,0x1
    0x20c9a73: lea    r13,[rsp+0x30]
    0x20c9a78: mov    rdi,r13
    0x20c9a7b: mov    rsi,r12
    0x20c9a7e: mov    rdx,rbp
    0x20c9a81: mov    r8,r14
    0x20c9a84: call   1f55800 <GameCore::AI::ValueManager::AmenityValue(GameCore::Player::Instance const&, GameCore::City::Instance const&, int, FixedPointT<8u>, int, int)@plt>
    0x20c9a89: mov    rdi,rbx
    0x20c9a8c: mov    rsi,r13
    0x20c9a8f: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x20c9a94: test   al,al
    0x20c9a96: mov    rsi,rbx
    0x20c9a99: cmovne rsi,r13
    0x20c9a9d: mov    rdi,rbx
    0x20c9aa0: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x20c9aa5: lea    rbp,[rsp+0x10]
    0x20c9aaa: mov    rdi,rbp
    0x20c9aad: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x20c9ab2: mov    rdi,rbp
    0x20c9ab5: lea    rsi,[rsp+0x20]
    0x20c9aba: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x20c9abf: test   al,al
    0x20c9ac1: jne    20c9a30
    0x20c9ac7: lea    rdi,[rsp+0x18]
    0x20c9acc: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c9ad1: add    DWORD PTR [r15+0xc0],eax
    0x20c9ad8: mov    al,0x1
    0x20c9ada: add    rsp,0x38
    0x20c9ade: pop    rbx
    0x20c9adf: pop    r12
    0x20c9ae1: pop    r13
    0x20c9ae3: pop    r14
    0x20c9ae5: pop    r15
    0x20c9ae7: pop    rbp
    0x20c9ae8: ret
    */
    xp2::unimplemented(0x20c9980);
}

} // namespace xp2::GameCore::AI
