#include "xp2/GameCore/AI/AllianceTradeRoutesAnalyzer.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20bc140
void AllianceTradeRoutesAnalyzer::Reset(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bc140: mov    BYTE PTR [rsi+0xcc],0x0
    0x20bc147: ret
    */
    xp2::unimplemented(0x20bc140);
}

// XP2 pending 0x20bc150
bool AllianceTradeRoutesAnalyzer::GetNext(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bc150: cmp    QWORD PTR [rsi+0x80],0x0
    0x20bc158: je     20bc16c
    0x20bc15a: cmp    DWORD PTR [rsi+0x40],0xffffffff
    0x20bc15e: je     20bc16f
    0x20bc160: cmp    BYTE PTR [rsi+0xcc],0x0
    0x20bc167: je     20bc172
    0x20bc169: xor    eax,eax
    0x20bc16b: ret
    0x20bc16c: xor    eax,eax
    0x20bc16e: ret
    0x20bc16f: xor    eax,eax
    0x20bc171: ret
    0x20bc172: mov    BYTE PTR [rsi+0xcc],0x1
    0x20bc179: mov    al,0x1
    0x20bc17b: ret
    */
    xp2::unimplemented(0x20bc150);
}

// XP2 pending 0x20bc180
void AllianceTradeRoutesAnalyzer::ClearCollection(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bc180: ret
    */
    xp2::unimplemented(0x20bc180);
}

} // namespace xp2::GameCore::AI
