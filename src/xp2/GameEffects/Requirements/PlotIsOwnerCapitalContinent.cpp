#include "xp2/GameEffects/Requirements/PlotIsOwnerCapitalContinent.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x238e800
void PlotIsOwnerCapitalContinent::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x238e800: ret
    */
    xp2::unimplemented(0x238e800);
}

// XP2 pending 0x24354e0
PlotIsOwnerCapitalContinent::~PlotIsOwnerCapitalContinent() {
    /* XP2 assembly
    0x24354e0: push   rbx
    0x24354e1: mov    rbx,rdi
    0x24354e4: call   1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x24354e9: mov    rdi,rbx
    0x24354ec: pop    rbx
    0x24354ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24354e0);
}

// XP2 pending 0x25482e0
PlotIsOwnerCapitalContinent::PlotIsOwnerCapitalContinent() {
    /* XP2 assembly
    0x25482e0: push   rbx
    0x25482e1: mov    rbx,rdi
    0x25482e4: call   1e05bb0 <GameEffects::Requirements::PlotRequirement::PlotRequirement()@plt>
    0x25482e9: mov    rax,QWORD PTR [rip+0x15ce698]        # 3b16988 <vtable for GameEffects::Requirements::PlotIsOwnerCapitalContinent+0xc8650>
    0x25482f0: add    rax,0x10
    0x25482f4: mov    QWORD PTR [rbx],rax
    0x25482f7: pop    rbx
    0x25482f8: ret
    */
    xp2::unimplemented(0x25482e0);
}

} // namespace xp2::GameEffects::Requirements
