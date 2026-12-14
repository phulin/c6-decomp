#include "xp2/GameEffects/Requirements/PlotTerrainTypeMatches.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x238ffc0
void PlotTerrainTypeMatches::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x238ffc0: ret
    */
    xp2::unimplemented(0x238ffc0);
}

// XP2 pending 0x2435570
PlotTerrainTypeMatches::~PlotTerrainTypeMatches() {
    /* XP2 assembly
    0x2435570: push   rbx
    0x2435571: mov    rbx,rdi
    0x2435574: call   1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x2435579: mov    rdi,rbx
    0x243557c: pop    rbx
    0x243557d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2435570);
}

// XP2 pending 0x254c600
PlotTerrainTypeMatches::PlotTerrainTypeMatches() {
    /* XP2 assembly
    0x254c600: push   rbx
    0x254c601: mov    rbx,rdi
    0x254c604: call   1e05bb0 <GameEffects::Requirements::PlotRequirement::PlotRequirement()@plt>
    0x254c609: mov    rax,QWORD PTR [rip+0x15c8650]        # 3b14c60 <vtable for GameEffects::Requirements::PlotTerrainTypeMatches+0xc6588>
    0x254c610: add    rax,0x10
    0x254c614: mov    QWORD PTR [rbx],rax
    0x254c617: pop    rbx
    0x254c618: ret
    */
    xp2::unimplemented(0x254c600);
}

} // namespace xp2::GameEffects::Requirements
