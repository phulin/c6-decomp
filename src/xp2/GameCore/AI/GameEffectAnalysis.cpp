#include "xp2/GameCore/AI/GameEffectAnalysis.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20df110
GameEffectAnalysis::AnalysisData::AnalysisData() {
    /* XP2 assembly
    0x20df110: mov    rax,QWORD PTR [rip+0x1a2df81]        # 3b0d098 <vtable for GameCore::AI::GameEffectAnalysis::AnalysisData+0xfc160>
    0x20df117: add    rax,0x10
    0x20df11b: mov    QWORD PTR [rdi],rax
    0x20df11e: ret
    */
    xp2::unimplemented(0x20df110);
}

// XP2 pending 0x20e0c40
// XP2 pending 0x20e2340
GameEffectAnalysis::AnalysisData::~AnalysisData() {
    /* XP2 assembly
    0x20e0c40: push   rbx
    0x20e0c41: mov    rbx,rdi
    0x20e0c44: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e0c49: mov    rdi,rbx
    0x20e0c4c: pop    rbx
    0x20e0c4d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    /* XP2 assembly
    0x20e2340: mov    rax,QWORD PTR [rip+0x1a2ad51]        # 3b0d098 <vtable for GameCore::AI::GameEffectAnalysis::AnalysisData+0xfc160>
    0x20e2347: add    rax,0x10
    0x20e234b: mov    QWORD PTR [rdi],rax
    0x20e234e: ret
    */
    xp2::unimplemented(0x20e0c40);
}

} // namespace xp2::GameCore::AI
