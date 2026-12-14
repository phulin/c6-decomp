#include "xp2/GameEffects/Requirements/PlotDistrictIsDefended.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x238cbf0
void PlotDistrictIsDefended::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x238cbf0: ret
    */
    xp2::unimplemented(0x238cbf0);
}

// XP2 pending 0x2435420
PlotDistrictIsDefended::~PlotDistrictIsDefended() {
    /* XP2 assembly
    0x2435420: push   rbx
    0x2435421: mov    rbx,rdi
    0x2435424: call   1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x2435429: mov    rdi,rbx
    0x243542c: pop    rbx
    0x243542d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2435420);
}

// XP2 pending 0x2541510
PlotDistrictIsDefended::PlotDistrictIsDefended() {
    /* XP2 assembly
    0x2541510: push   rbx
    0x2541511: mov    rbx,rdi
    0x2541514: call   1e05bb0 <GameEffects::Requirements::PlotRequirement::PlotRequirement()@plt>
    0x2541519: mov    rax,QWORD PTR [rip+0x15cbec8]        # 3b0d3e8 <vtable for GameEffects::Requirements::PlotDistrictIsDefended+0xbf790>
    0x2541520: add    rax,0x10
    0x2541524: mov    QWORD PTR [rbx],rax
    0x2541527: pop    rbx
    0x2541528: ret
    */
    xp2::unimplemented(0x2541510);
}

} // namespace xp2::GameEffects::Requirements
