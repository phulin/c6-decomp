#include "xp2/GameCore/AI/PlayerKnowledge.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x1fffab0
PlayerKnowledge::PlayerKnowledge() {
    /* XP2 assembly
    0x1fffab0: mov    DWORD PTR [rdi],0xffffffff
    0x1fffab6: add    rdi,0x4
    0x1fffaba: xor    esi,esi
    0x1fffabc: jmp    1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    */
    xp2::unimplemented(0x1fffab0);
}

// XP2 pending 0x1fffad0
void PlayerKnowledge::Update() {
    /* XP2 assembly
    0x1fffad0: push   rbp
    0x1fffad1: push   r15
    0x1fffad3: push   r14
    0x1fffad5: push   r13
    0x1fffad7: push   r12
    0x1fffad9: push   rbx
    0x1fffada: sub    rsp,0x28
    0x1fffade: mov    rbx,rdi
    0x1fffae1: cmp    DWORD PTR [rbx],0xffffffff
    0x1fffae4: je     1fffbcd
    0x1fffaea: lea    rdi,[rbx+0x4]
    0x1fffaee: xor    esi,esi
    0x1fffaf0: mov    QWORD PTR [rsp+0x8],rdi
    0x1fffaf5: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x1fffafa: mov    edi,DWORD PTR [rbx]
    0x1fffafc: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x1fffb01: mov    rbx,rax
    0x1fffb04: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x1fffb09: mov    rdi,rax
    0x1fffb0c: call   1e724c0 <GameCore::Game::Instance::GetVictoryManager()@plt>
    0x1fffb11: mov    rdi,rax
    0x1fffb14: call   1eb20f0 <GameCore::Game::VictoryManager::GetVictoryRequirements() const@plt>
    0x1fffb19: mov    r13,QWORD PTR [rax]
    0x1fffb1c: mov    r12,QWORD PTR [rax+0x8]
    0x1fffb20: cmp    r13,r12
    0x1fffb23: je     1fffbcd
    0x1fffb29: nop    DWORD PTR [rax+0x0]
    0x1fffb30: mov    ebp,DWORD PTR [r13+0x0]
    0x1fffb34: mov    rdi,rbx
    0x1fffb37: call   1eb03c0 <GameCore::Player::Instance::GetTeam() const@plt>
    0x1fffb3c: cmp    ebp,eax
    0x1fffb3e: jne    1fffbc0
    0x1fffb44: mov    rdi,QWORD PTR [r13+0x10]
    0x1fffb48: test   rdi,rdi
    0x1fffb4b: je     1fffbc0
    0x1fffb4d: mov    rax,QWORD PTR [rdi]
    0x1fffb50: lea    rsi,[rsp+0x4]
    0x1fffb55: mov    rdx,rsp
    0x1fffb58: call   QWORD PTR [rax+0x60]
    0x1fffb5b: test   al,al
    0x1fffb5d: je     1fffbc0
    0x1fffb5f: mov    eax,DWORD PTR [rsp]
    0x1fffb62: test   eax,eax
    0x1fffb64: jle    1fffbc0
    0x1fffb66: mov    esi,DWORD PTR [rsp+0x4]
    0x1fffb6a: lea    rbp,[rsp+0x18]
    0x1fffb6f: mov    rdi,rbp
    0x1fffb72: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1fffb77: mov    esi,DWORD PTR [rsp]
    0x1fffb7a: lea    r15,[rsp+0x10]
    0x1fffb7f: mov    rdi,r15
    0x1fffb82: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1fffb87: lea    r14,[rsp+0x20]
    0x1fffb8c: mov    rdi,r14
    0x1fffb8f: mov    rsi,rbp
    0x1fffb92: mov    rdx,r15
    0x1fffb95: call   1dff260 <FixedPointT<8u>::operator/(FixedPointT<8u> const&) const@plt>
    0x1fffb9a: mov    rbp,QWORD PTR [rsp+0x8]
    0x1fffb9f: mov    rdi,rbp
    0x1fffba2: mov    rsi,r14
    0x1fffba5: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x1fffbaa: test   al,al
    0x1fffbac: mov    rsi,rbp
    0x1fffbaf: cmovne rsi,r14
    0x1fffbb3: mov    rdi,rbp
    0x1fffbb6: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x1fffbbb: nop    DWORD PTR [rax+rax*1+0x0]
    0x1fffbc0: add    r13,0x30
    0x1fffbc4: cmp    r12,r13
    0x1fffbc7: jne    1fffb30
    0x1fffbcd: add    rsp,0x28
    0x1fffbd1: pop    rbx
    0x1fffbd2: pop    r12
    0x1fffbd4: pop    r13
    0x1fffbd6: pop    r14
    0x1fffbd8: pop    r15
    0x1fffbda: pop    rbp
    0x1fffbdb: ret
    */
    xp2::unimplemented(0x1fffad0);
}

// XP2 pending 0x2003e10
void PlayerKnowledge::Initialize(GameCore::PlayerTypes player) {
    /* XP2 assembly
    0x2003e10: mov    DWORD PTR [rdi],esi
    0x2003e12: ret
    */
    xp2::unimplemented(0x2003e10);
}

// XP2 pending 0x20046c0
GameCore::FixedPoint PlayerKnowledge::VictoryProgress() const {
    /* XP2 assembly
    0x20046c0: push   rbx
    0x20046c1: mov    rbx,rdi
    0x20046c4: add    rsi,0x4
    0x20046c8: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20046cd: mov    rax,rbx
    0x20046d0: pop    rbx
    0x20046d1: ret
    */
    xp2::unimplemented(0x20046c0);
}

// XP2 pending 0x20081e0
PlayerKnowledge::PlayerKnowledge(GameCore::AI::PlayerKnowledge &&) {
    /* XP2 assembly
    0x20081e0: mov    eax,DWORD PTR [rsi]
    0x20081e2: mov    DWORD PTR [rdi],eax
    0x20081e4: add    rdi,0x4
    0x20081e8: add    rsi,0x4
    0x20081ec: jmp    1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    */
    xp2::unimplemented(0x20081e0);
}

// XP2 pending 0x2008c40
PlayerKnowledge::PlayerKnowledge(const GameCore::AI::PlayerKnowledge &) {
    /* XP2 assembly
    0x2008c40: mov    eax,DWORD PTR [rsi]
    0x2008c42: mov    DWORD PTR [rdi],eax
    0x2008c44: add    rdi,0x4
    0x2008c48: add    rsi,0x4
    0x2008c4c: jmp    1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    */
    xp2::unimplemented(0x2008c40);
}

} // namespace xp2::GameCore::AI
