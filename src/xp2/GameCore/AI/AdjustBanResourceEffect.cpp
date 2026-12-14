#include "xp2/GameCore/AI/AdjustBanResourceEffect.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20c3af0
bool AdjustBanResourceEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const xp2::Type<"GameCore::AI::GameEffectAnalysis::AnalysisData"> * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20c3af0: push   rbp
    0x20c3af1: push   r15
    0x20c3af3: push   r14
    0x20c3af5: push   r13
    0x20c3af7: push   r12
    0x20c3af9: push   rbx
    0x20c3afa: push   rax
    0x20c3afb: mov    r12,rsi
    0x20c3afe: mov    rdi,QWORD PTR [r12+0x80]
    0x20c3b06: test   rdi,rdi
    0x20c3b09: je     20c3c38
    0x20c3b0f: cmp    DWORD PTR [r12+0x4c],0xffffffff
    0x20c3b15: je     20c3c38
    0x20c3b1b: call   1f32e70 <GameCore::Player::Instance::GetResources() const@plt>
    0x20c3b20: mov    esi,DWORD PTR [r12+0x4c]
    0x20c3b25: mov    edx,0x1
    0x20c3b2a: mov    rdi,rax
    0x20c3b2d: call   1f8ba50 <GameCore::Player::Resources::GetAvailableResourceAmount(GameCore::ResourceTypes, bool) const@plt>
    0x20c3b32: mov    r14b,0x1
    0x20c3b35: test   eax,eax
    0x20c3b37: jne    20c3c3b
    0x20c3b3d: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x20c3b42: mov    rdi,rax
    0x20c3b45: call   1ee92e0 <GameCore::Player::Manager::GetAliveMajors() const@plt>
    0x20c3b4a: mov    r15,rax
    0x20c3b4d: mov    rdi,r15
    0x20c3b50: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x20c3b55: mov    rbp,rax
    0x20c3b58: mov    rdi,r15
    0x20c3b5b: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x20c3b60: mov    r15,rax
    0x20c3b63: cmp    rbp,r15
    0x20c3b66: je     20c3c3b
    0x20c3b6c: mov    r13d,0x3c
    0x20c3b72: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20c3b80: mov    rdi,QWORD PTR [r12+0x80]
    0x20c3b88: cmp    QWORD PTR [rbp+0x0],rdi
    0x20c3b8c: je     20c3c29
    0x20c3b92: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x20c3b97: mov    rbx,rax
    0x20c3b9a: mov    rdi,QWORD PTR [rbp+0x0]
    0x20c3b9e: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20c3ba3: mov    rdi,rbx
    0x20c3ba6: mov    esi,eax
    0x20c3ba8: call   1fb9230 <GameCore::Player::Diplomacy::HasAllied(GameCore::PlayerTypes) const@plt>
    0x20c3bad: test   al,al
    0x20c3baf: jne    20c3c29
    0x20c3bb1: mov    rbx,QWORD PTR [r12+0x80]
    0x20c3bb9: mov    rdi,QWORD PTR [rbp+0x0]
    0x20c3bbd: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20c3bc2: mov    rdi,rbx
    0x20c3bc5: mov    esi,eax
    0x20c3bc7: call   1f09ab0 <GameCore::Player::Instance::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x20c3bcc: mov    ebx,0x64
    0x20c3bd1: test   al,al
    0x20c3bd3: jne    20c3c03
    0x20c3bd5: mov    rdi,QWORD PTR [r12+0x80]
    0x20c3bdd: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x20c3be2: mov    rbx,rax
    0x20c3be5: mov    rdi,QWORD PTR [rbp+0x0]
    0x20c3be9: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20c3bee: mov    rdi,rbx
    0x20c3bf1: mov    esi,eax
    0x20c3bf3: call   1ec31a0 <GameCore::Player::Diplomacy::HasDenounced(GameCore::PlayerTypes) const@plt>
    0x20c3bf8: test   al,al
    0x20c3bfa: mov    ebx,0x19
    0x20c3bff: cmovne ebx,r13d
    0x20c3c03: mov    rdi,QWORD PTR [rbp+0x0]
    0x20c3c07: call   1f32e70 <GameCore::Player::Instance::GetResources() const@plt>
    0x20c3c0c: mov    esi,DWORD PTR [r12+0x4c]
    0x20c3c11: mov    edx,0x1
    0x20c3c16: mov    rdi,rax
    0x20c3c19: call   1f8ba50 <GameCore::Player::Resources::GetAvailableResourceAmount(GameCore::ResourceTypes, bool) const@plt>
    0x20c3c1e: imul   eax,ebx
    0x20c3c21: add    DWORD PTR [r12+0xc0],eax
    0x20c3c29: add    rbp,0x8
    0x20c3c2d: cmp    r15,rbp
    0x20c3c30: jne    20c3b80
    0x20c3c36: jmp    20c3c3b
    0x20c3c38: xor    r14d,r14d
    0x20c3c3b: mov    eax,r14d
    0x20c3c3e: add    rsp,0x8
    0x20c3c42: pop    rbx
    0x20c3c43: pop    r12
    0x20c3c45: pop    r13
    0x20c3c47: pop    r14
    0x20c3c49: pop    r15
    0x20c3c4b: pop    rbp
    0x20c3c4c: ret
    */
    xp2::unimplemented(0x20c3af0);
}

// XP2 pending 0x20e0c10
xp2::Type<"GameCore::AI::GameEffectAnalysis::AnalysisData"> * AdjustBanResourceEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20e0c10: xor    eax,eax
    0x20e0c12: ret
    */
    xp2::unimplemented(0x20e0c10);
}

} // namespace xp2::GameCore::AI
