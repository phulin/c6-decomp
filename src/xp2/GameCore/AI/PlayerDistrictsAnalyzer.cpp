#include "xp2/GameCore/AI/PlayerDistrictsAnalyzer.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20bcb50
void PlayerDistrictsAnalyzer::Reset(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bcb50: mov    QWORD PTR [rsi+0x78],0x0
    0x20bcb58: cmp    QWORD PTR [rsi+0x80],0x0
    0x20bcb60: je     20bcb6d
    0x20bcb62: mov    DWORD PTR [rsi+0xd0],0x0
    0x20bcb6c: ret
    0x20bcb6d: cmp    DWORD PTR [rsi+0x1c],0xffffffff
    0x20bcb71: je     20bcb84
    0x20bcb73: mov    DWORD PTR [rsi+0xd0],0x0
    0x20bcb7d: mov    BYTE PTR [rsi+0xcc],0x0
    0x20bcb84: ret
    */
    xp2::unimplemented(0x20bcb50);
}

// XP2 pending 0x20bcb90
bool PlayerDistrictsAnalyzer::GetNext(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bcb90: push   rbp
    0x20bcb91: push   rbx
    0x20bcb92: push   rax
    0x20bcb93: mov    rbx,rsi
    0x20bcb96: cmp    QWORD PTR [rbx+0x80],0x0
    0x20bcb9e: je     20bcc2c
    0x20bcba4: mov    ebp,DWORD PTR [rbx+0xd0]
    0x20bcbaa: mov    rdi,QWORD PTR [rbx+0x80]
    0x20bcbb1: call   1e16f80 <GameCore::Player::Instance::GetDistricts() const@plt>
    0x20bcbb6: mov    rdi,rax
    0x20bcbb9: call   1f94e90 <GameCore::Player::Districts::GetList() const@plt>
    0x20bcbbe: mov    rdi,rax
    0x20bcbc1: call   1e1acb0 <RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::GetLastIndex() const@plt>
    0x20bcbc6: cmp    ebp,eax
    0x20bcbc8: jg     20bcc3b
    0x20bcbca: nop    WORD PTR [rax+rax*1+0x0]
    0x20bcbd0: mov    rdi,QWORD PTR [rbx+0x80]
    0x20bcbd7: call   1e16f80 <GameCore::Player::Instance::GetDistricts() const@plt>
    0x20bcbdc: mov    rdi,rax
    0x20bcbdf: call   1f94e90 <GameCore::Player::Districts::GetList() const@plt>
    0x20bcbe4: mov    esi,DWORD PTR [rbx+0xd0]
    0x20bcbea: lea    ecx,[rsi+0x1]
    0x20bcbed: mov    DWORD PTR [rbx+0xd0],ecx
    0x20bcbf3: mov    rdi,rax
    0x20bcbf6: call   1e06200 <RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::GetAtIndex(int) const@plt>
    0x20bcbfb: mov    QWORD PTR [rbx+0x78],rax
    0x20bcbff: test   rax,rax
    0x20bcc02: jne    20bcc46
    0x20bcc04: mov    ebp,DWORD PTR [rbx+0xd0]
    0x20bcc0a: mov    rdi,QWORD PTR [rbx+0x80]
    0x20bcc11: call   1e16f80 <GameCore::Player::Instance::GetDistricts() const@plt>
    0x20bcc16: mov    rdi,rax
    0x20bcc19: call   1f94e90 <GameCore::Player::Districts::GetList() const@plt>
    0x20bcc1e: mov    rdi,rax
    0x20bcc21: call   1e1acb0 <RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::GetLastIndex() const@plt>
    0x20bcc26: cmp    ebp,eax
    0x20bcc28: jle    20bcbd0
    0x20bcc2a: jmp    20bcc3b
    0x20bcc2c: cmp    DWORD PTR [rbx+0x1c],0xffffffff
    0x20bcc30: je     20bcc3b
    0x20bcc32: cmp    BYTE PTR [rbx+0xcc],0x0
    0x20bcc39: je     20bcc3f
    0x20bcc3b: xor    eax,eax
    0x20bcc3d: jmp    20bcc48
    0x20bcc3f: mov    BYTE PTR [rbx+0xcc],0x1
    0x20bcc46: mov    al,0x1
    0x20bcc48: add    rsp,0x8
    0x20bcc4c: pop    rbx
    0x20bcc4d: pop    rbp
    0x20bcc4e: ret
    */
    xp2::unimplemented(0x20bcb90);
}

// XP2 pending 0x20bcc50
void PlayerDistrictsAnalyzer::ClearCollection(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bcc50: mov    QWORD PTR [rsi+0x78],0x0
    0x20bcc58: ret
    */
    xp2::unimplemented(0x20bcc50);
}

} // namespace xp2::GameCore::AI
