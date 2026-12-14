#include "xp2/GameCore/AI/PlayerGaveMostInfluenceRequirement.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20f08b0
xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> PlayerGaveMostInfluenceRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
    /* XP2 assembly
    0x20f08b0: xor    eax,eax
    0x20f08b2: ret
    */
    xp2::unimplemented(0x20f08b0);
}

// XP2 pending 0x20f08c0
bool PlayerGaveMostInfluenceRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> data, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20f08c0: push   rbp
    0x20f08c1: push   r15
    0x20f08c3: push   r14
    0x20f08c5: push   rbx
    0x20f08c6: push   rax
    0x20f08c7: mov    rbx,rsi
    0x20f08ca: cmp    DWORD PTR [rbx+0x40],0xffffffff
    0x20f08ce: je     20f092c
    0x20f08d0: cmp    QWORD PTR [rbx+0x80],0x0
    0x20f08d8: je     20f092c
    0x20f08da: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x20f08df: mov    esi,DWORD PTR [rbx+0x40]
    0x20f08e2: mov    rdi,rax
    0x20f08e5: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x20f08ea: mov    r14,rax
    0x20f08ed: mov    rdi,r14
    0x20f08f0: call   1e05e60 <GameCore::Player::Instance::GetInfluence() const@plt>
    0x20f08f5: mov    rdi,rax
    0x20f08f8: call   1fb95b0 <GameCore::Player::Influence::GetMostTokensReceived() const@plt>
    0x20f08fd: mov    r15d,eax
    0x20f0900: mov    rdi,r14
    0x20f0903: call   1e05e60 <GameCore::Player::Instance::GetInfluence() const@plt>
    0x20f0908: mov    rbp,rax
    0x20f090b: mov    rdi,QWORD PTR [rbx+0x80]
    0x20f0912: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20f0917: mov    rdi,rbp
    0x20f091a: mov    esi,eax
    0x20f091c: call   1fb9078 <GameCore::Player::Influence::GetTokensReceived(GameCore::PlayerTypes) const@plt>
    0x20f0921: add    eax,DWORD PTR [rbx+0x8]
    0x20f0924: cmp    r15d,eax
    0x20f0927: setl   al
    0x20f092a: jmp    20f092e
    0x20f092c: xor    eax,eax
    0x20f092e: add    rsp,0x8
    0x20f0932: pop    rbx
    0x20f0933: pop    r14
    0x20f0935: pop    r15
    0x20f0937: pop    rbp
    0x20f0938: ret
    */
    xp2::unimplemented(0x20f08c0);
}

} // namespace xp2::GameCore::AI
