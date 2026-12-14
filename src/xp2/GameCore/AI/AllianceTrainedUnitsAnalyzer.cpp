#include "xp2/GameCore/AI/AllianceTrainedUnitsAnalyzer.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20bc0e0
void AllianceTrainedUnitsAnalyzer::Reset(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bc0e0: mov    QWORD PTR [rsi+0x90],0x0
    0x20bc0eb: mov    BYTE PTR [rsi+0xcc],0x0
    0x20bc0f2: ret
    */
    xp2::unimplemented(0x20bc0e0);
}

// XP2 pending 0x20bc100
bool AllianceTrainedUnitsAnalyzer::GetNext(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bc100: cmp    QWORD PTR [rsi+0x80],0x0
    0x20bc108: je     20bc11c
    0x20bc10a: cmp    DWORD PTR [rsi+0x40],0xffffffff
    0x20bc10e: je     20bc11f
    0x20bc110: cmp    BYTE PTR [rsi+0xcc],0x0
    0x20bc117: je     20bc122
    0x20bc119: xor    eax,eax
    0x20bc11b: ret
    0x20bc11c: xor    eax,eax
    0x20bc11e: ret
    0x20bc11f: xor    eax,eax
    0x20bc121: ret
    0x20bc122: mov    BYTE PTR [rsi+0xcc],0x1
    0x20bc129: mov    al,0x1
    0x20bc12b: ret
    */
    xp2::unimplemented(0x20bc100);
}

// XP2 pending 0x20bc130
void AllianceTrainedUnitsAnalyzer::ClearCollection(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bc130: ret
    */
    xp2::unimplemented(0x20bc130);
}

} // namespace xp2::GameCore::AI
