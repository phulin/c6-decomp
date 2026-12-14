#include "xp2/GameCore/AI/PlayerPlotYieldsAnalyzer.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20bcc60
void PlayerPlotYieldsAnalyzer::Reset(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bcc60: cmp    QWORD PTR [rsi+0x88],0x0
    0x20bcc68: je     20bcc74
    0x20bcc6a: mov    DWORD PTR [rsi+0xd0],0x0
    0x20bcc74: ret
    */
    xp2::unimplemented(0x20bcc60);
}

// XP2 pending 0x20bcc80
bool PlayerPlotYieldsAnalyzer::GetNext(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bcc80: cmp    QWORD PTR [rsi+0x88],0x0
    0x20bcc88: je     20bcc96
    0x20bcc8a: cmp    DWORD PTR [rsi+0xd0],0x0
    0x20bcc91: jle    20bcc99
    0x20bcc93: xor    eax,eax
    0x20bcc95: ret
    0x20bcc96: xor    eax,eax
    0x20bcc98: ret
    0x20bcc99: mov    DWORD PTR [rsi+0xd0],0x1
    0x20bcca3: mov    al,0x1
    0x20bcca5: ret
    */
    xp2::unimplemented(0x20bcc80);
}

// XP2 pending 0x20bccb0
void PlayerPlotYieldsAnalyzer::ClearCollection(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bccb0: ret
    */
    xp2::unimplemented(0x20bccb0);
}

} // namespace xp2::GameCore::AI
