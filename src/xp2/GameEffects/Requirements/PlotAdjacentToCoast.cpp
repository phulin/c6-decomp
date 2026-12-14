#include "xp2/GameEffects/Requirements/PlotAdjacentToCoast.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x238bc60
void PlotAdjacentToCoast::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x238bc60: ret
    */
    xp2::unimplemented(0x238bc60);
}

// XP2 pending 0x2435380
PlotAdjacentToCoast::~PlotAdjacentToCoast() {
    /* XP2 assembly
    0x2435380: push   rbx
    0x2435381: mov    rbx,rdi
    0x2435384: call   1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x2435389: mov    rdi,rbx
    0x243538c: pop    rbx
    0x243538d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2435380);
}

// XP2 pending 0x253d4e0
PlotAdjacentToCoast::PlotAdjacentToCoast() {
    /* XP2 assembly
    0x253d4e0: push   rbx
    0x253d4e1: mov    rbx,rdi
    0x253d4e4: call   1e55470 <GameEffects::Requirements::AdjacentPlotRequirement::AdjacentPlotRequirement()@plt>
    0x253d4e9: mov    rax,QWORD PTR [rip+0x15cf3f8]        # 3b0c8e8 <vtable for GameEffects::Requirements::PlotAdjacentToCoast+0xbf230>
    0x253d4f0: add    rax,0x10
    0x253d4f4: mov    QWORD PTR [rbx],rax
    0x253d4f7: pop    rbx
    0x253d4f8: ret
    */
    xp2::unimplemented(0x253d4e0);
}

} // namespace xp2::GameEffects::Requirements
