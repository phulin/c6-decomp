#include "xp2/GameCore/AI/AdjustOpenBordersInfluenceEffect.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20d8ef0
xp2::Type<"GameCore::AI::GameEffectAnalysis::AnalysisData"> * AdjustOpenBordersInfluenceEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20d8ef0: xor    eax,eax
    0x20d8ef2: ret
    */
    xp2::unimplemented(0x20d8ef0);
}

// XP2 pending 0x20d8f00
bool AdjustOpenBordersInfluenceEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const xp2::Type<"GameCore::AI::GameEffectAnalysis::AnalysisData"> * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20d8f00: push   rbp
    0x20d8f01: push   r15
    0x20d8f03: push   r14
    0x20d8f05: push   rbx
    0x20d8f06: push   rax
    0x20d8f07: mov    r14,rsi
    0x20d8f0a: cmp    QWORD PTR [r14+0x80],0x0
    0x20d8f12: je     20d8f83
    0x20d8f14: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x20d8f19: mov    rdi,rax
    0x20d8f1c: call   1f0a5d0 <GameCore::Game::Instance::GetPlayerManager()@plt>
    0x20d8f21: mov    rdi,rax
    0x20d8f24: call   1f089d0 <GameCore::Player::Manager::GetAliveMinors() const@plt>
    0x20d8f29: mov    r15,rax
    0x20d8f2c: mov    rdi,r15
    0x20d8f2f: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x20d8f34: mov    rbx,rax
    0x20d8f37: mov    rdi,r15
    0x20d8f3a: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x20d8f3f: mov    r15,rax
    0x20d8f42: cmp    rbx,r15
    0x20d8f45: je     20d8f83
    0x20d8f47: nop    WORD PTR [rax+rax*1+0x0]
    0x20d8f50: mov    rdi,QWORD PTR [rbx]
    0x20d8f53: call   1e05e60 <GameCore::Player::Instance::GetInfluence() const@plt>
    0x20d8f58: mov    rdi,rax
    0x20d8f5b: call   1fb8c08 <GameCore::Player::Influence::GetSuzerain() const@plt>
    0x20d8f60: mov    ebp,eax
    0x20d8f62: mov    rdi,QWORD PTR [r14+0x80]
    0x20d8f69: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20d8f6e: cmp    ebp,eax
    0x20d8f70: je     20d8f7a
    0x20d8f72: add    DWORD PTR [r14+0xc0],0xa
    0x20d8f7a: add    rbx,0x8
    0x20d8f7e: cmp    r15,rbx
    0x20d8f81: jne    20d8f50
    0x20d8f83: mov    al,0x1
    0x20d8f85: add    rsp,0x8
    0x20d8f89: pop    rbx
    0x20d8f8a: pop    r14
    0x20d8f8c: pop    r15
    0x20d8f8e: pop    rbp
    0x20d8f8f: ret
    */
    xp2::unimplemented(0x20d8f00);
}

} // namespace xp2::GameCore::AI
