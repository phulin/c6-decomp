#include "xp2/GameCore/AI/GameRequirementAnalysis.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20f38b0
GameRequirementAnalysis::AnalysisData::AnalysisData() {
    /* XP2 assembly
    0x20f38b0: mov    rax,QWORD PTR [rip+0x1a27c11]        # 3b1b4c8 <vtable for GameCore::AI::GameRequirementAnalysis::AnalysisData+0x105e80>
    0x20f38b7: add    rax,0x10
    0x20f38bb: mov    QWORD PTR [rdi],rax
    0x20f38be: ret
    */
    xp2::unimplemented(0x20f38b0);
}

// XP2 pending 0x20f38e0
// XP2 pending 0x20f39b0
GameRequirementAnalysis::AnalysisData::~AnalysisData() {
    /* XP2 assembly
    0x20f38e0: push   rbx
    0x20f38e1: mov    rbx,rdi
    0x20f38e4: call   1e244e0 <GameCore::AI::GameRequirementAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20f38e9: mov    rdi,rbx
    0x20f38ec: pop    rbx
    0x20f38ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    /* XP2 assembly
    0x20f39b0: mov    rax,QWORD PTR [rip+0x1a27b11]        # 3b1b4c8 <vtable for GameCore::AI::GameRequirementAnalysis::AnalysisData+0x105e80>
    0x20f39b7: add    rax,0x10
    0x20f39bb: mov    QWORD PTR [rdi],rax
    0x20f39be: ret
    */
    xp2::unimplemented(0x20f38e0);
}

} // namespace xp2::GameCore::AI
