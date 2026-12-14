#include "xp2/GameEffects/Requirements/PlotIsFreshWater.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x238e740
void PlotIsFreshWater::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x238e740: ret
    */
    xp2::unimplemented(0x238e740);
}

// XP2 pending 0x2435480
PlotIsFreshWater::~PlotIsFreshWater() {
    /* XP2 assembly
    0x2435480: push   rbx
    0x2435481: mov    rbx,rdi
    0x2435484: call   1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x2435489: mov    rdi,rbx
    0x243548c: pop    rbx
    0x243548d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2435480);
}

// XP2 pending 0x2546b40
PlotIsFreshWater::PlotIsFreshWater() {
    /* XP2 assembly
    0x2546b40: push   rbx
    0x2546b41: mov    rbx,rdi
    0x2546b44: call   1e05bb0 <GameEffects::Requirements::PlotRequirement::PlotRequirement()@plt>
    0x2546b49: mov    rax,QWORD PTR [rip+0x15c3fa8]        # 3b0aaf8 <vtable for GameEffects::Requirements::PlotIsFreshWater+0xbcac0>
    0x2546b50: add    rax,0x10
    0x2546b54: mov    QWORD PTR [rbx],rax
    0x2546b57: pop    rbx
    0x2546b58: ret
    */
    xp2::unimplemented(0x2546b40);
}

} // namespace xp2::GameEffects::Requirements
