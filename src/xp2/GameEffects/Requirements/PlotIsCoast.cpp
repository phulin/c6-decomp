#include "xp2/GameEffects/Requirements/PlotIsCoast.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x238e6c0
void PlotIsCoast::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x238e6c0: ret
    */
    xp2::unimplemented(0x238e6c0);
}

// XP2 pending 0x2435440
PlotIsCoast::~PlotIsCoast() {
    /* XP2 assembly
    0x2435440: push   rbx
    0x2435441: mov    rbx,rdi
    0x2435444: call   1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x2435449: mov    rdi,rbx
    0x243544c: pop    rbx
    0x243544d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2435440);
}

// XP2 pending 0x2545b80
PlotIsCoast::PlotIsCoast() {
    /* XP2 assembly
    0x2545b80: push   rbx
    0x2545b81: mov    rbx,rdi
    0x2545b84: call   1e05bb0 <GameEffects::Requirements::PlotRequirement::PlotRequirement()@plt>
    0x2545b89: mov    rax,QWORD PTR [rip+0x15c0880]        # 3b06410 <vtable for GameEffects::Requirements::PlotIsCoast+0xb85d8>
    0x2545b90: add    rax,0x10
    0x2545b94: mov    QWORD PTR [rbx],rax
    0x2545b97: pop    rbx
    0x2545b98: ret
    */
    xp2::unimplemented(0x2545b80);
}

} // namespace xp2::GameEffects::Requirements
