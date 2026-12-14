#include "xp2/GameEffects/Requirements/PlotIsHills.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x238e780
void PlotIsHills::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x238e780: ret
    */
    xp2::unimplemented(0x238e780);
}

// XP2 pending 0x24354a0
PlotIsHills::~PlotIsHills() {
    /* XP2 assembly
    0x24354a0: push   rbx
    0x24354a1: mov    rbx,rdi
    0x24354a4: call   1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x24354a9: mov    rdi,rbx
    0x24354ac: pop    rbx
    0x24354ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24354a0);
}

// XP2 pending 0x2547320
PlotIsHills::PlotIsHills() {
    /* XP2 assembly
    0x2547320: push   rbx
    0x2547321: mov    rbx,rdi
    0x2547324: call   1e05bb0 <GameEffects::Requirements::PlotRequirement::PlotRequirement()@plt>
    0x2547329: mov    rax,QWORD PTR [rip+0x15d6b70]        # 3b1dea0 <vtable for GameEffects::Requirements::PlotIsHills+0xcfd68>
    0x2547330: add    rax,0x10
    0x2547334: mov    QWORD PTR [rbx],rax
    0x2547337: pop    rbx
    0x2547338: ret
    */
    xp2::unimplemented(0x2547320);
}

} // namespace xp2::GameEffects::Requirements
