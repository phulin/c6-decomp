#include "xp2/GameEffects/Requirements/AdjacentPlotRequirement.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x2434f90
AdjacentPlotRequirement::~AdjacentPlotRequirement() {
    /* XP2 assembly
    0x2434f90: ud2
    */
    xp2::unimplemented(0x2434f90);
}

// XP2 pending 0x2539b20
AdjacentPlotRequirement::AdjacentPlotRequirement() {
    /* XP2 assembly
    0x2539b20: push   rbx
    0x2539b21: mov    rbx,rdi
    0x2539b24: call   1e05bb0 <GameEffects::Requirements::PlotRequirement::PlotRequirement()@plt>
    0x2539b29: mov    rax,QWORD PTR [rip+0x15d6dd8]        # 3b10908 <vtable for GameEffects::Requirements::AdjacentPlotRequirement+0xc5c20>
    0x2539b30: add    rax,0x10
    0x2539b34: mov    QWORD PTR [rbx],rax
    0x2539b37: pop    rbx
    0x2539b38: ret
    */
    xp2::unimplemented(0x2539b20);
}

} // namespace xp2::GameEffects::Requirements
