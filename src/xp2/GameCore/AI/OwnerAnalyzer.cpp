#include "xp2/GameCore/AI/OwnerAnalyzer.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20bc770
void OwnerAnalyzer::Reset(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bc770: mov    BYTE PTR [rsi+0xcc],0x0
    0x20bc777: ret
    */
    xp2::unimplemented(0x20bc770);
}

// XP2 pending 0x20bc780
bool OwnerAnalyzer::GetNext(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bc780: cmp    BYTE PTR [rsi+0xcc],0x0
    0x20bc787: je     20bc78c
    0x20bc789: xor    eax,eax
    0x20bc78b: ret
    0x20bc78c: mov    BYTE PTR [rsi+0xcc],0x1
    0x20bc793: mov    al,0x1
    0x20bc795: ret
    */
    xp2::unimplemented(0x20bc780);
}

// XP2 pending 0x20bc7a0
void OwnerAnalyzer::ClearCollection(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bc7a0: ret
    */
    xp2::unimplemented(0x20bc7a0);
}

} // namespace xp2::GameCore::AI
