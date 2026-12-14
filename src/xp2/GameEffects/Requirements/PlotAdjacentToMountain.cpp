#include "xp2/GameEffects/Requirements/PlotAdjacentToMountain.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x238bd20
void PlotAdjacentToMountain::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x238bd20: ret
    */
    xp2::unimplemented(0x238bd20);
}

// XP2 pending 0x24353c0
PlotAdjacentToMountain::~PlotAdjacentToMountain() {
    /* XP2 assembly
    0x24353c0: push   rbx
    0x24353c1: mov    rbx,rdi
    0x24353c4: call   1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x24353c9: mov    rdi,rbx
    0x24353cc: pop    rbx
    0x24353cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24353c0);
}

// XP2 pending 0x253e4c0
PlotAdjacentToMountain::PlotAdjacentToMountain() {
    /* XP2 assembly
    0x253e4c0: push   rbx
    0x253e4c1: mov    rbx,rdi
    0x253e4c4: call   1e55470 <GameEffects::Requirements::AdjacentPlotRequirement::AdjacentPlotRequirement()@plt>
    0x253e4c9: mov    rax,QWORD PTR [rip+0x15d8dc8]        # 3b17298 <vtable for GameEffects::Requirements::PlotAdjacentToMountain+0xc99c0>
    0x253e4d0: add    rax,0x10
    0x253e4d4: mov    QWORD PTR [rbx],rax
    0x253e4d7: pop    rbx
    0x253e4d8: ret
    */
    xp2::unimplemented(0x253e4c0);
}

} // namespace xp2::GameEffects::Requirements
