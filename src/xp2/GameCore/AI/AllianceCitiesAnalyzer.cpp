#include "xp2/GameCore/AI/AllianceCitiesAnalyzer.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20bbe40
void AllianceCitiesAnalyzer::Reset(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bbe40: mov    BYTE PTR [rsi+0xcc],0x0
    0x20bbe47: mov    DWORD PTR [rsi+0xd0],0x0
    0x20bbe51: ret
    */
    xp2::unimplemented(0x20bbe40);
}

// XP2 pending 0x20bbe60
bool AllianceCitiesAnalyzer::GetNext(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bbe60: push   rbp
    0x20bbe61: push   r14
    0x20bbe63: push   rbx
    0x20bbe64: mov    rbx,rsi
    0x20bbe67: mov    rdi,QWORD PTR [rbx+0x80]
    0x20bbe6e: test   rdi,rdi
    0x20bbe71: je     20bbee2
    0x20bbe73: cmp    DWORD PTR [rbx+0x40],0xffffffff
    0x20bbe77: je     20bbee2
    0x20bbe79: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x20bbe7e: mov    r14,rax
    0x20bbe81: mov    ebp,DWORD PTR [rbx+0xd0]
    0x20bbe87: mov    rdi,r14
    0x20bbe8a: call   1e17130 <GameCore::Player::Cities::GetList() const@plt>
    0x20bbe8f: mov    rdi,rax
    0x20bbe92: call   1e36d80 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::GetLastIndex() const@plt>
    0x20bbe97: cmp    ebp,eax
    0x20bbe99: jg     20bbee2
    0x20bbe9b: nop    DWORD PTR [rax+rax*1+0x0]
    0x20bbea0: mov    rdi,r14
    0x20bbea3: call   1e17130 <GameCore::Player::Cities::GetList() const@plt>
    0x20bbea8: mov    esi,DWORD PTR [rbx+0xd0]
    0x20bbeae: lea    ecx,[rsi+0x1]
    0x20bbeb1: mov    DWORD PTR [rbx+0xd0],ecx
    0x20bbeb7: mov    rdi,rax
    0x20bbeba: call   1e8c0b0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::GetAtIndex(int) const@plt>
    0x20bbebf: mov    QWORD PTR [rbx+0x70],rax
    0x20bbec3: test   rax,rax
    0x20bbec6: jne    20bbee9
    0x20bbec8: mov    ebp,DWORD PTR [rbx+0xd0]
    0x20bbece: mov    rdi,r14
    0x20bbed1: call   1e17130 <GameCore::Player::Cities::GetList() const@plt>
    0x20bbed6: mov    rdi,rax
    0x20bbed9: call   1e36d80 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::GetLastIndex() const@plt>
    0x20bbede: cmp    ebp,eax
    0x20bbee0: jle    20bbea0
    0x20bbee2: xor    eax,eax
    0x20bbee4: pop    rbx
    0x20bbee5: pop    r14
    0x20bbee7: pop    rbp
    0x20bbee8: ret
    0x20bbee9: mov    al,0x1
    0x20bbeeb: jmp    20bbee4
    */
    xp2::unimplemented(0x20bbe60);
}

// XP2 pending 0x20bbef0
void AllianceCitiesAnalyzer::ClearCollection(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bbef0: mov    QWORD PTR [rsi+0x70],0x0
    0x20bbef8: ret
    */
    xp2::unimplemented(0x20bbef0);
}

} // namespace xp2::GameCore::AI
