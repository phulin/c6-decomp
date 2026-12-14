#include "xp2/GameEffects/Requirements/PlotIsImpassable.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23c7b60
void PlotIsImpassable::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23c7b60: ret
    */
    xp2::unimplemented(0x23c7b60);
}

// XP2 pending 0x2437190
PlotIsImpassable::~PlotIsImpassable() {
    /* XP2 assembly
    0x2437190: push   rbx
    0x2437191: mov    rbx,rdi
    0x2437194: call   1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x2437199: mov    rdi,rbx
    0x243719c: pop    rbx
    0x243719d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2437190);
}

// XP2 pending 0x25d88f0
PlotIsImpassable::PlotIsImpassable() {
    /* XP2 assembly
    0x25d88f0: push   rbx
    0x25d88f1: mov    rbx,rdi
    0x25d88f4: call   1e05bb0 <GameEffects::Requirements::PlotRequirement::PlotRequirement()@plt>
    0x25d88f9: mov    rax,QWORD PTR [rip+0x153fe70]        # 3b18770 <vtable for GameEffects::Requirements::PlotIsImpassable+0xc1408>
    0x25d8900: add    rax,0x10
    0x25d8904: mov    QWORD PTR [rbx],rax
    0x25d8907: pop    rbx
    0x25d8908: ret
    */
    xp2::unimplemented(0x25d88f0);
}

} // namespace xp2::GameEffects::Requirements
