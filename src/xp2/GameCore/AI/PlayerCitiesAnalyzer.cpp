#include "xp2/GameCore/AI/PlayerCitiesAnalyzer.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20bca60
void PlayerCitiesAnalyzer::Reset(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bca60: mov    QWORD PTR [rsi+0x70],0x0
    0x20bca68: cmp    QWORD PTR [rsi+0x80],0x0
    0x20bca70: je     20bca7d
    0x20bca72: mov    QWORD PTR [rsi+0xd0],0x0
    0x20bca7d: ret
    */
    xp2::unimplemented(0x20bca60);
}

// XP2 pending 0x20bca80
bool PlayerCitiesAnalyzer::GetNext(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bca80: push   rbp
    0x20bca81: push   rbx
    0x20bca82: push   rax
    0x20bca83: mov    rbx,rsi
    0x20bca86: cmp    QWORD PTR [rbx+0x80],0x0
    0x20bca8e: je     20bcb2f
    0x20bca94: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20bcaa0: mov    ebp,DWORD PTR [rbx+0xd0]
    0x20bcaa6: mov    rdi,QWORD PTR [rbx+0x80]
    0x20bcaad: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x20bcab2: mov    rdi,rax
    0x20bcab5: call   1e17130 <GameCore::Player::Cities::GetList() const@plt>
    0x20bcaba: mov    rdi,rax
    0x20bcabd: call   1e36d80 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::GetLastIndex() const@plt>
    0x20bcac2: cmp    ebp,eax
    0x20bcac4: jg     20bcb0f
    0x20bcac6: mov    rdi,QWORD PTR [rbx+0x80]
    0x20bcacd: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x20bcad2: mov    rdi,rax
    0x20bcad5: call   1e17130 <GameCore::Player::Cities::GetList() const@plt>
    0x20bcada: mov    esi,DWORD PTR [rbx+0xd0]
    0x20bcae0: lea    ecx,[rsi+0x1]
    0x20bcae3: mov    DWORD PTR [rbx+0xd0],ecx
    0x20bcae9: mov    rdi,rax
    0x20bcaec: call   1e8c0b0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::GetAtIndex(int) const@plt>
    0x20bcaf1: mov    QWORD PTR [rbx+0x70],rax
    0x20bcaf5: test   rax,rax
    0x20bcaf8: je     20bcaa0
    0x20bcafa: mov    rdi,rax
    0x20bcafd: call   1f5df80 <GameCore::City::CInstance::IsDelayedDeath() const@plt>
    0x20bcb02: test   al,al
    0x20bcb04: jne    20bcaa0
    0x20bcb06: add    DWORD PTR [rbx+0xd4],0x1
    0x20bcb0d: jmp    20bcb2b
    0x20bcb0f: mov    eax,DWORD PTR [rbx+0xd4]
    0x20bcb15: lea    ecx,[rax+0x1]
    0x20bcb18: mov    DWORD PTR [rbx+0xd4],ecx
    0x20bcb1e: cmp    eax,0x4
    0x20bcb21: jg     20bcb2f
    0x20bcb23: mov    QWORD PTR [rbx+0x70],0x0
    0x20bcb2b: mov    al,0x1
    0x20bcb2d: jmp    20bcb31
    0x20bcb2f: xor    eax,eax
    0x20bcb31: add    rsp,0x8
    0x20bcb35: pop    rbx
    0x20bcb36: pop    rbp
    0x20bcb37: ret
    */
    xp2::unimplemented(0x20bca80);
}

// XP2 pending 0x20bcb40
void PlayerCitiesAnalyzer::ClearCollection(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bcb40: mov    QWORD PTR [rsi+0x70],0x0
    0x20bcb48: ret
    */
    xp2::unimplemented(0x20bcb40);
}

} // namespace xp2::GameCore::AI
