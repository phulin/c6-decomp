#include "xp2/GameCore/AI/AdjustNoGreatPersonPtsEffect.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20c9cf0
xp2::Type<"GameCore::AI::GameEffectAnalysis::AnalysisData"> * AdjustNoGreatPersonPtsEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20c9cf0: xor    eax,eax
    0x20c9cf2: ret
    */
    xp2::unimplemented(0x20c9cf0);
}

// XP2 pending 0x20c9d00
bool AdjustNoGreatPersonPtsEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const xp2::Type<"GameCore::AI::GameEffectAnalysis::AnalysisData"> * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20c9d00: push   rbp
    0x20c9d01: push   r15
    0x20c9d03: push   r14
    0x20c9d05: push   r13
    0x20c9d07: push   r12
    0x20c9d09: push   rbx
    0x20c9d0a: sub    rsp,0x38
    0x20c9d0e: mov    r15,rsi
    0x20c9d11: mov    eax,DWORD PTR [r15+0x6c]
    0x20c9d15: mov    DWORD PTR [rsp+0xc],eax
    0x20c9d19: mov    rdi,rsp
    0x20c9d1c: xor    esi,esi
    0x20c9d1e: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c9d23: mov    rdi,QWORD PTR [r15+0x80]
    0x20c9d2a: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20c9d2f: cmp    eax,DWORD PTR [r15+0x40]
    0x20c9d33: jne    20c9eb8
    0x20c9d39: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x20c9d3e: mov    rdi,rax
    0x20c9d41: call   1ee92e0 <GameCore::Player::Manager::GetAliveMajors() const@plt>
    0x20c9d46: mov    rbx,rax
    0x20c9d49: mov    rdi,rbx
    0x20c9d4c: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x20c9d51: mov    rbp,rax
    0x20c9d54: mov    rdi,rbx
    0x20c9d57: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x20c9d5c: mov    r12,rax
    0x20c9d5f: cmp    rbp,r12
    0x20c9d62: je     20c9e32
    0x20c9d68: nop    DWORD PTR [rax+rax*1+0x0]
    0x20c9d70: mov    rdi,QWORD PTR [rbp+0x0]
    0x20c9d74: mov    rax,QWORD PTR [r15+0x80]
    0x20c9d7b: cmp    rdi,rax
    0x20c9d7e: je     20c9dd0
    0x20c9d80: mov    rdi,rax
    0x20c9d83: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x20c9d88: mov    r13,rax
    0x20c9d8b: mov    rdi,QWORD PTR [rbp+0x0]
    0x20c9d8f: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20c9d94: mov    rdi,r13
    0x20c9d97: mov    esi,eax
    0x20c9d99: call   1fb9230 <GameCore::Player::Diplomacy::HasAllied(GameCore::PlayerTypes) const@plt>
    0x20c9d9e: test   al,al
    0x20c9da0: jne    20c9e25
    0x20c9da6: mov    rdi,QWORD PTR [rbp+0x0]
    0x20c9daa: call   1f7fe50 <GameCore::Player::Instance::GetGreatPeoplePoints() const@plt>
    0x20c9daf: lea    rbx,[rsp+0x8]
    0x20c9db4: mov    rdi,rbx
    0x20c9db7: mov    rsi,rax
    0x20c9dba: mov    edx,DWORD PTR [rsp+0xc]
    0x20c9dbe: call   1edd880 <GameCore::Player::GreatPeoplePoints::GetPointsEarnedThisTurn(GameCore::GreatPersonClassTypes) const@plt>
    0x20c9dc3: mov    rdi,rsp
    0x20c9dc6: mov    rsi,rbx
    0x20c9dc9: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x20c9dce: jmp    20c9e25
    0x20c9dd0: call   1f7fe50 <GameCore::Player::Instance::GetGreatPeoplePoints() const@plt>
    0x20c9dd5: lea    rbx,[rsp+0x30]
    0x20c9dda: mov    rdi,rbx
    0x20c9ddd: mov    rsi,rax
    0x20c9de0: mov    edx,DWORD PTR [rsp+0xc]
    0x20c9de4: call   1edd880 <GameCore::Player::GreatPeoplePoints::GetPointsEarnedThisTurn(GameCore::GreatPersonClassTypes) const@plt>
    0x20c9de9: mov    esi,0x2
    0x20c9dee: mov    r13,r12
    0x20c9df1: lea    r12,[rsp+0x10]
    0x20c9df6: mov    rdi,r12
    0x20c9df9: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c9dfe: mov    r14,r15
    0x20c9e01: lea    r15,[rsp+0x8]
    0x20c9e06: mov    rdi,r15
    0x20c9e09: mov    rsi,rbx
    0x20c9e0c: mov    rdx,r12
    0x20c9e0f: mov    r12,r13
    0x20c9e12: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20c9e17: mov    rdi,rsp
    0x20c9e1a: mov    rsi,r15
    0x20c9e1d: mov    r15,r14
    0x20c9e20: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x20c9e25: add    rbp,0x8
    0x20c9e29: cmp    r12,rbp
    0x20c9e2c: jne    20c9d70
    0x20c9e32: lea    rbx,[rsp+0x28]
    0x20c9e37: mov    rsi,rsp
    0x20c9e3a: mov    rdi,rbx
    0x20c9e3d: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20c9e42: mov    rax,QWORD PTR [rip+0x1a42bb7]        # 3b0ca00 <GameCore::YIELD_GOLD-0xfaefc>
    0x20c9e49: mov    edx,DWORD PTR [rax]
    0x20c9e4b: mov    rcx,QWORD PTR [r15+0x80]
    0x20c9e52: lea    rbp,[rsp+0x8]
    0x20c9e57: mov    rdi,rbp
    0x20c9e5a: mov    rsi,rbx
    0x20c9e5d: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x20c9e62: lea    r14,[rsp+0x20]
    0x20c9e67: mov    rdi,r14
    0x20c9e6a: mov    rsi,rbp
    0x20c9e6d: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20c9e72: movss  xmm0,DWORD PTR [r15+0xbc]
    0x20c9e7b: lea    rbp,[rsp+0x18]
    0x20c9e80: mov    rdi,rbp
    0x20c9e83: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20c9e88: mov    ecx,DWORD PTR [r15+0xb4]
    0x20c9e8f: mov    r8d,DWORD PTR [r15+0xb8]
    0x20c9e96: lea    rbx,[rsp+0x10]
    0x20c9e9b: mov    rdi,rbx
    0x20c9e9e: mov    rsi,r14
    0x20c9ea1: mov    rdx,rbp
    0x20c9ea4: call   1ea41f0 <GameCore::AI::ValueManager::DiscountTimedIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int, int)@plt>
    0x20c9ea9: mov    rdi,rbx
    0x20c9eac: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c9eb1: add    DWORD PTR [r15+0xc0],eax
    0x20c9eb8: mov    al,0x1
    0x20c9eba: add    rsp,0x38
    0x20c9ebe: pop    rbx
    0x20c9ebf: pop    r12
    0x20c9ec1: pop    r13
    0x20c9ec3: pop    r14
    0x20c9ec5: pop    r15
    0x20c9ec7: pop    rbp
    0x20c9ec8: ret
    */
    xp2::unimplemented(0x20c9d00);
}

} // namespace xp2::GameCore::AI
