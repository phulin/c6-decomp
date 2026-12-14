#include "xp2/GameEffects/Requirements/PlotAdjacentToRiver.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x238c300
void PlotAdjacentToRiver::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x238c300: ret
    */
    xp2::unimplemented(0x238c300);
}

// XP2 pending 0x2435400
PlotAdjacentToRiver::~PlotAdjacentToRiver() {
    /* XP2 assembly
    0x2435400: push   rbx
    0x2435401: mov    rbx,rdi
    0x2435404: call   1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x2435409: mov    rdi,rbx
    0x243540c: pop    rbx
    0x243540d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2435400);
}

// XP2 pending 0x253fcb0
PlotAdjacentToRiver::PlotAdjacentToRiver() {
    /* XP2 assembly
    0x253fcb0: push   rbx
    0x253fcb1: mov    rbx,rdi
    0x253fcb4: call   1e05bb0 <GameEffects::Requirements::PlotRequirement::PlotRequirement()@plt>
    0x253fcb9: mov    rax,QWORD PTR [rip+0x15d7e08]        # 3b17ac8 <vtable for GameEffects::Requirements::PlotAdjacentToRiver+0xc9fb0>
    0x253fcc0: add    rax,0x10
    0x253fcc4: mov    QWORD PTR [rbx],rax
    0x253fcc7: pop    rbx
    0x253fcc8: ret
    */
    xp2::unimplemented(0x253fcb0);
}

} // namespace xp2::GameEffects::Requirements
