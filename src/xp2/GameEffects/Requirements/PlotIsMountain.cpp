#include "xp2/GameEffects/Requirements/PlotIsMountain.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23c7bb0
void PlotIsMountain::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23c7bb0: ret
    */
    xp2::unimplemented(0x23c7bb0);
}

// XP2 pending 0x24371b0
PlotIsMountain::~PlotIsMountain() {
    /* XP2 assembly
    0x24371b0: push   rbx
    0x24371b1: mov    rbx,rdi
    0x24371b4: call   1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x24371b9: mov    rdi,rbx
    0x24371bc: pop    rbx
    0x24371bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24371b0);
}

// XP2 pending 0x25d90d0
PlotIsMountain::PlotIsMountain() {
    /* XP2 assembly
    0x25d90d0: push   rbx
    0x25d90d1: mov    rbx,rdi
    0x25d90d4: call   1e05bb0 <GameEffects::Requirements::PlotRequirement::PlotRequirement()@plt>
    0x25d90d9: mov    rax,QWORD PTR [rip+0x1531a70]        # 3b0ab50 <vtable for GameEffects::Requirements::PlotIsMountain+0xb36e8>
    0x25d90e0: add    rax,0x10
    0x25d90e4: mov    QWORD PTR [rbx],rax
    0x25d90e7: pop    rbx
    0x25d90e8: ret
    */
    xp2::unimplemented(0x25d90d0);
}

} // namespace xp2::GameEffects::Requirements
