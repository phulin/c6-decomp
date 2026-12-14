#include "xp2/GameCore/AI/SinglePlotYieldsAnalyzer.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20bcd80
void SinglePlotYieldsAnalyzer::Reset(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bcd80: cmp    QWORD PTR [rsi+0x88],0x0
    0x20bcd88: je     20bcd94
    0x20bcd8a: mov    DWORD PTR [rsi+0xd0],0x0
    0x20bcd94: ret
    */
    xp2::unimplemented(0x20bcd80);
}

// XP2 pending 0x20bcda0
bool SinglePlotYieldsAnalyzer::GetNext(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bcda0: cmp    QWORD PTR [rsi+0x88],0x0
    0x20bcda8: je     20bcdb6
    0x20bcdaa: cmp    DWORD PTR [rsi+0xd0],0x0
    0x20bcdb1: jle    20bcdb9
    0x20bcdb3: xor    eax,eax
    0x20bcdb5: ret
    0x20bcdb6: xor    eax,eax
    0x20bcdb8: ret
    0x20bcdb9: mov    DWORD PTR [rsi+0xd0],0x1
    0x20bcdc3: mov    al,0x1
    0x20bcdc5: ret
    */
    xp2::unimplemented(0x20bcda0);
}

// XP2 pending 0x20bcdd0
void SinglePlotYieldsAnalyzer::ClearCollection(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bcdd0: ret
    */
    xp2::unimplemented(0x20bcdd0);
}

} // namespace xp2::GameCore::AI
