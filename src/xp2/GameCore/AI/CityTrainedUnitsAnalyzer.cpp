#include "xp2/GameCore/AI/CityTrainedUnitsAnalyzer.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20bc490
void CityTrainedUnitsAnalyzer::Reset(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bc490: mov    BYTE PTR [rsi+0xcc],0x0
    0x20bc497: mov    DWORD PTR [rsi+0xd0],0x0
    0x20bc4a1: ret
    */
    xp2::unimplemented(0x20bc490);
}

// XP2 pending 0x20bc4b0
bool CityTrainedUnitsAnalyzer::GetNext(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bc4b0: cmp    QWORD PTR [rsi+0x70],0x0
    0x20bc4b5: je     20bc4c3
    0x20bc4b7: cmp    BYTE PTR [rsi+0xcc],0x0
    0x20bc4be: je     20bc4c6
    0x20bc4c0: xor    eax,eax
    0x20bc4c2: ret
    0x20bc4c3: xor    eax,eax
    0x20bc4c5: ret
    0x20bc4c6: mov    BYTE PTR [rsi+0xcc],0x1
    0x20bc4cd: mov    al,0x1
    0x20bc4cf: ret
    */
    xp2::unimplemented(0x20bc4b0);
}

// XP2 pending 0x20bc4d0
void CityTrainedUnitsAnalyzer::ClearCollection(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bc4d0: ret
    */
    xp2::unimplemented(0x20bc4d0);
}

} // namespace xp2::GameCore::AI
