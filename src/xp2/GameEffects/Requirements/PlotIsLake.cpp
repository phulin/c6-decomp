#include "xp2/GameEffects/Requirements/PlotIsLake.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x238e7c0
void PlotIsLake::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x238e7c0: ret
    */
    xp2::unimplemented(0x238e7c0);
}

// XP2 pending 0x24354c0
PlotIsLake::~PlotIsLake() {
    /* XP2 assembly
    0x24354c0: push   rbx
    0x24354c1: mov    rbx,rdi
    0x24354c4: call   1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x24354c9: mov    rdi,rbx
    0x24354cc: pop    rbx
    0x24354cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24354c0);
}

// XP2 pending 0x2547b00
PlotIsLake::PlotIsLake() {
    /* XP2 assembly
    0x2547b00: push   rbx
    0x2547b01: mov    rbx,rdi
    0x2547b04: call   1e05bb0 <GameEffects::Requirements::PlotRequirement::PlotRequirement()@plt>
    0x2547b09: mov    rax,QWORD PTR [rip+0x15c7f78]        # 3b0fa88 <vtable for GameEffects::Requirements::PlotIsLake+0xc1850>
    0x2547b10: add    rax,0x10
    0x2547b14: mov    QWORD PTR [rbx],rax
    0x2547b17: pop    rbx
    0x2547b18: ret
    */
    xp2::unimplemented(0x2547b00);
}

} // namespace xp2::GameEffects::Requirements
