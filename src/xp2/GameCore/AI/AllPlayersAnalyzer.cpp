#include "xp2/GameCore/AI/AllPlayersAnalyzer.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20bbbc0
void AllPlayersAnalyzer::Reset(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bbbc0: cmp    QWORD PTR [rsi+0x80],0x0
    0x20bbbc8: setne  BYTE PTR [rsi+0xcc]
    0x20bbbcf: mov    DWORD PTR [rsi+0xd0],0x0
    0x20bbbd9: ret
    */
    xp2::unimplemented(0x20bbbc0);
}

// XP2 pending 0x20bbbe0
bool AllPlayersAnalyzer::GetNext(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bbbe0: push   r14
    0x20bbbe2: push   rbx
    0x20bbbe3: push   rax
    0x20bbbe4: mov    r14,rsi
    0x20bbbe7: cmp    BYTE PTR [r14+0xcc],0x0
    0x20bbbef: je     20bbc08
    0x20bbbf1: mov    DWORD PTR [r14+0xd0],0x40
    0x20bbbfc: mov    BYTE PTR [r14+0xcc],0x0
    0x20bbc04: mov    al,0x1
    0x20bbc06: jmp    20bbc85
    0x20bbc08: mov    ebx,DWORD PTR [r14+0xd0]
    0x20bbc0f: cmp    ebx,0x3f
    0x20bbc12: jg     20bbc83
    0x20bbc14: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20bbc20: lea    eax,[rbx+0x1]
    0x20bbc23: mov    DWORD PTR [r14+0xd0],eax
    0x20bbc2a: cmp    DWORD PTR [r14+0x40],0xffffffff
    0x20bbc2f: je     20bbc46
    0x20bbc31: mov    rdi,QWORD PTR [r14+0x80]
    0x20bbc38: test   rdi,rdi
    0x20bbc3b: je     20bbc46
    0x20bbc3d: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20bbc42: cmp    eax,ebx
    0x20bbc44: jne    20bbc77
    0x20bbc46: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x20bbc4b: mov    rdi,rax
    0x20bbc4e: mov    esi,ebx
    0x20bbc50: call   1f59220 <GameCore::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x20bbc55: test   al,al
    0x20bbc57: je     20bbc77
    0x20bbc59: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x20bbc5e: mov    rdi,rax
    0x20bbc61: mov    esi,ebx
    0x20bbc63: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x20bbc68: mov    rbx,rax
    0x20bbc6b: mov    rdi,rbx
    0x20bbc6e: call   1fb6350 <GameCore::Player::Instance::IsAlive() const@plt>
    0x20bbc73: test   al,al
    0x20bbc75: jne    20bbc8d
    0x20bbc77: mov    ebx,DWORD PTR [r14+0xd0]
    0x20bbc7e: cmp    ebx,0x40
    0x20bbc81: jl     20bbc20
    0x20bbc83: xor    eax,eax
    0x20bbc85: add    rsp,0x8
    0x20bbc89: pop    rbx
    0x20bbc8a: pop    r14
    0x20bbc8c: ret
    0x20bbc8d: mov    QWORD PTR [r14+0x80],rbx
    0x20bbc94: mov    al,0x1
    0x20bbc96: jmp    20bbc85
    */
    xp2::unimplemented(0x20bbbe0);
}

// XP2 pending 0x20bbca0
void AllPlayersAnalyzer::ClearCollection(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bbca0: mov    QWORD PTR [rsi+0x80],0x0
    0x20bbcab: ret
    */
    xp2::unimplemented(0x20bbca0);
}

} // namespace xp2::GameCore::AI
