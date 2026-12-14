#include "xp2/GameEffects/Requirements/PlotAdjacentToLake.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x238bcc0
void PlotAdjacentToLake::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x238bcc0: ret
    */
    xp2::unimplemented(0x238bcc0);
}

// XP2 pending 0x24353a0
PlotAdjacentToLake::~PlotAdjacentToLake() {
    /* XP2 assembly
    0x24353a0: push   rbx
    0x24353a1: mov    rbx,rdi
    0x24353a4: call   1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x24353a9: mov    rdi,rbx
    0x24353ac: pop    rbx
    0x24353ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24353a0);
}

// XP2 pending 0x253dcd0
PlotAdjacentToLake::PlotAdjacentToLake() {
    /* XP2 assembly
    0x253dcd0: push   rbx
    0x253dcd1: mov    rbx,rdi
    0x253dcd4: call   1e55470 <GameEffects::Requirements::AdjacentPlotRequirement::AdjacentPlotRequirement()@plt>
    0x253dcd9: mov    rax,QWORD PTR [rip+0x15dcd70]        # 3b1aa50 <vtable for GameEffects::Requirements::PlotAdjacentToLake+0xcd288>
    0x253dce0: add    rax,0x10
    0x253dce4: mov    QWORD PTR [rbx],rax
    0x253dce7: pop    rbx
    0x253dce8: ret
    */
    xp2::unimplemented(0x253dcd0);
}

} // namespace xp2::GameEffects::Requirements
