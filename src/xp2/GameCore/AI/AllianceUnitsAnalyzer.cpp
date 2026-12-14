#include "xp2/GameCore/AI/AllianceUnitsAnalyzer.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20bc190
void AllianceUnitsAnalyzer::Reset(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bc190: mov    QWORD PTR [rsi+0x90],0x0
    0x20bc19b: mov    BYTE PTR [rsi+0xcc],0x0
    0x20bc1a2: cmp    QWORD PTR [rsi+0x80],0x0
    0x20bc1aa: je     20bc1c1
    0x20bc1ac: mov    QWORD PTR [rsi+0xd0],0x0
    0x20bc1b7: mov    DWORD PTR [rsi+0xd8],0x0
    0x20bc1c1: ret
    */
    xp2::unimplemented(0x20bc190);
}

// XP2 pending 0x20bc1d0
bool AllianceUnitsAnalyzer::GetNext(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bc1d0: push   rbp
    0x20bc1d1: push   rbx
    0x20bc1d2: push   rax
    0x20bc1d3: mov    rbx,rsi
    0x20bc1d6: cmp    QWORD PTR [rbx+0x80],0x0
    0x20bc1de: je     20bc28d
    0x20bc1e4: cmp    DWORD PTR [rbx+0x40],0xffffffff
    0x20bc1e8: je     20bc28d
    0x20bc1ee: cmp    BYTE PTR [rbx+0xcc],0x0
    0x20bc1f5: jne    20bc28d
    0x20bc1fb: mov    ebp,DWORD PTR [rbx+0xd0]
    0x20bc201: mov    rdi,QWORD PTR [rbx+0x80]
    0x20bc208: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x20bc20d: mov    rdi,rax
    0x20bc210: call   1f34760 <GameCore::Player::Units::GetList() const@plt>
    0x20bc215: mov    rdi,rax
    0x20bc218: call   1f8d030 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::GetLastIndex() const@plt>
    0x20bc21d: cmp    ebp,eax
    0x20bc21f: jg     20bc28d
    0x20bc221: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20bc230: mov    rdi,QWORD PTR [rbx+0x80]
    0x20bc237: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x20bc23c: mov    rdi,rax
    0x20bc23f: call   1f34760 <GameCore::Player::Units::GetList() const@plt>
    0x20bc244: mov    esi,DWORD PTR [rbx+0xd0]
    0x20bc24a: lea    ecx,[rsi+0x1]
    0x20bc24d: mov    DWORD PTR [rbx+0xd0],ecx
    0x20bc253: mov    rdi,rax
    0x20bc256: call   1e543c0 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::GetAtIndex(int) const@plt>
    0x20bc25b: mov    QWORD PTR [rbx+0x90],rax
    0x20bc262: test   rax,rax
    0x20bc265: jne    20bc296
    0x20bc267: mov    ebp,DWORD PTR [rbx+0xd0]
    0x20bc26d: mov    rdi,QWORD PTR [rbx+0x80]
    0x20bc274: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x20bc279: mov    rdi,rax
    0x20bc27c: call   1f34760 <GameCore::Player::Units::GetList() const@plt>
    0x20bc281: mov    rdi,rax
    0x20bc284: call   1f8d030 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::GetLastIndex() const@plt>
    0x20bc289: cmp    ebp,eax
    0x20bc28b: jle    20bc230
    0x20bc28d: xor    eax,eax
    0x20bc28f: add    rsp,0x8
    0x20bc293: pop    rbx
    0x20bc294: pop    rbp
    0x20bc295: ret
    0x20bc296: mov    al,0x1
    0x20bc298: jmp    20bc28f
    */
    xp2::unimplemented(0x20bc1d0);
}

// XP2 pending 0x20bc2a0
void AllianceUnitsAnalyzer::ClearCollection(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bc2a0: mov    QWORD PTR [rsi+0x90],0x0
    0x20bc2ab: ret
    */
    xp2::unimplemented(0x20bc2a0);
}

} // namespace xp2::GameCore::AI
