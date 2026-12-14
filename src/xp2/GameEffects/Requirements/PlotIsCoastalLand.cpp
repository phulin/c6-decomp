#include "xp2/GameEffects/Requirements/PlotIsCoastalLand.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x238e700
void PlotIsCoastalLand::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x238e700: ret
    */
    xp2::unimplemented(0x238e700);
}

// XP2 pending 0x2435460
PlotIsCoastalLand::~PlotIsCoastalLand() {
    /* XP2 assembly
    0x2435460: push   rbx
    0x2435461: mov    rbx,rdi
    0x2435464: call   1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x2435469: mov    rdi,rbx
    0x243546c: pop    rbx
    0x243546d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2435460);
}

// XP2 pending 0x2546360
PlotIsCoastalLand::PlotIsCoastalLand() {
    /* XP2 assembly
    0x2546360: push   rbx
    0x2546361: mov    rbx,rdi
    0x2546364: call   1e05bb0 <GameEffects::Requirements::PlotRequirement::PlotRequirement()@plt>
    0x2546369: mov    rax,QWORD PTR [rip+0x15d9538]        # 3b1f8a8 <vtable for GameEffects::Requirements::PlotIsCoastalLand+0xd1970>
    0x2546370: add    rax,0x10
    0x2546374: mov    QWORD PTR [rbx],rax
    0x2546377: pop    rbx
    0x2546378: ret
    */
    xp2::unimplemented(0x2546360);
}

} // namespace xp2::GameEffects::Requirements
