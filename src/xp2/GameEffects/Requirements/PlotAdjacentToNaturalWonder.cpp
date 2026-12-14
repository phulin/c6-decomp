#include "xp2/GameEffects/Requirements/PlotAdjacentToNaturalWonder.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x238bd80
void PlotAdjacentToNaturalWonder::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x238bd80: ret
    */
    xp2::unimplemented(0x238bd80);
}

// XP2 pending 0x24353e0
PlotAdjacentToNaturalWonder::~PlotAdjacentToNaturalWonder() {
    /* XP2 assembly
    0x24353e0: push   rbx
    0x24353e1: mov    rbx,rdi
    0x24353e4: call   1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x24353e9: mov    rdi,rbx
    0x24353ec: pop    rbx
    0x24353ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24353e0);
}

// XP2 pending 0x253ecb0
PlotAdjacentToNaturalWonder::PlotAdjacentToNaturalWonder() {
    /* XP2 assembly
    0x253ecb0: push   rbx
    0x253ecb1: mov    rbx,rdi
    0x253ecb4: call   1e55470 <GameEffects::Requirements::AdjacentPlotRequirement::AdjacentPlotRequirement()@plt>
    0x253ecb9: mov    rax,QWORD PTR [rip+0x15d2900]        # 3b115c0 <vtable for GameEffects::Requirements::PlotAdjacentToNaturalWonder+0xc3bd8>
    0x253ecc0: add    rax,0x10
    0x253ecc4: mov    QWORD PTR [rbx],rax
    0x253ecc7: pop    rbx
    0x253ecc8: ret
    */
    xp2::unimplemented(0x253ecb0);
}

} // namespace xp2::GameEffects::Requirements
