#include "xp2/GameCore/AI/AlliancePlayersAnalyzer.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20bc080
void AlliancePlayersAnalyzer::Reset(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bc080: mov    BYTE PTR [rsi+0xcc],0x0
    0x20bc087: mov    DWORD PTR [rsi+0xd0],0x0
    0x20bc091: ret
    */
    xp2::unimplemented(0x20bc080);
}

// XP2 pending 0x20bc0a0
bool AlliancePlayersAnalyzer::GetNext(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bc0a0: cmp    QWORD PTR [rsi+0x80],0x0
    0x20bc0a8: je     20bc0bc
    0x20bc0aa: cmp    DWORD PTR [rsi+0x40],0xffffffff
    0x20bc0ae: je     20bc0bf
    0x20bc0b0: cmp    BYTE PTR [rsi+0xcc],0x0
    0x20bc0b7: je     20bc0c2
    0x20bc0b9: xor    eax,eax
    0x20bc0bb: ret
    0x20bc0bc: xor    eax,eax
    0x20bc0be: ret
    0x20bc0bf: xor    eax,eax
    0x20bc0c1: ret
    0x20bc0c2: mov    BYTE PTR [rsi+0xcc],0x1
    0x20bc0c9: mov    al,0x1
    0x20bc0cb: ret
    */
    xp2::unimplemented(0x20bc0a0);
}

// XP2 pending 0x20bc0d0
void AlliancePlayersAnalyzer::ClearCollection(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bc0d0: ret
    */
    xp2::unimplemented(0x20bc0d0);
}

} // namespace xp2::GameCore::AI
