#include "xp2/GameCore/AI/PlayerUnitsAnalyzer.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20bccc0
void PlayerUnitsAnalyzer::Reset(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bccc0: mov    QWORD PTR [rsi+0x90],0x0
    0x20bcccb: cmp    QWORD PTR [rsi+0x80],0x0
    0x20bccd3: je     20bccdf
    0x20bccd5: mov    DWORD PTR [rsi+0xd0],0x0
    0x20bccdf: ret
    */
    xp2::unimplemented(0x20bccc0);
}

// XP2 pending 0x20bcce0
bool PlayerUnitsAnalyzer::GetNext(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bcce0: push   rbp
    0x20bcce1: push   rbx
    0x20bcce2: push   rax
    0x20bcce3: mov    rbx,rsi
    0x20bcce6: cmp    QWORD PTR [rbx+0x80],0x0
    0x20bccee: je     20bcd5d
    0x20bccf0: mov    ebp,DWORD PTR [rbx+0xd0]
    0x20bccf6: mov    rdi,QWORD PTR [rbx+0x80]
    0x20bccfd: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x20bcd02: mov    rdi,rax
    0x20bcd05: call   1f34760 <GameCore::Player::Units::GetList() const@plt>
    0x20bcd0a: mov    rdi,rax
    0x20bcd0d: call   1f8d030 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::GetLastIndex() const@plt>
    0x20bcd12: cmp    ebp,eax
    0x20bcd14: jg     20bcd5d
    0x20bcd16: mov    rdi,QWORD PTR [rbx+0x80]
    0x20bcd1d: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x20bcd22: mov    rdi,rax
    0x20bcd25: call   1f34760 <GameCore::Player::Units::GetList() const@plt>
    0x20bcd2a: mov    esi,DWORD PTR [rbx+0xd0]
    0x20bcd30: lea    ecx,[rsi+0x1]
    0x20bcd33: mov    DWORD PTR [rbx+0xd0],ecx
    0x20bcd39: mov    rdi,rax
    0x20bcd3c: call   1e543c0 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::GetAtIndex(int) const@plt>
    0x20bcd41: mov    QWORD PTR [rbx+0x90],rax
    0x20bcd48: test   rax,rax
    0x20bcd4b: je     20bccf0
    0x20bcd4d: mov    rdi,rax
    0x20bcd50: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x20bcd55: test   al,al
    0x20bcd57: jne    20bccf0
    0x20bcd59: mov    al,0x1
    0x20bcd5b: jmp    20bcd5f
    0x20bcd5d: xor    eax,eax
    0x20bcd5f: add    rsp,0x8
    0x20bcd63: pop    rbx
    0x20bcd64: pop    rbp
    0x20bcd65: ret
    */
    xp2::unimplemented(0x20bcce0);
}

// XP2 pending 0x20bcd70
void PlayerUnitsAnalyzer::ClearCollection(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bcd70: mov    QWORD PTR [rsi+0x90],0x0
    0x20bcd7b: ret
    */
    xp2::unimplemented(0x20bcd70);
}

} // namespace xp2::GameCore::AI
