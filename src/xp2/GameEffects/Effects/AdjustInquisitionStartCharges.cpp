#include "xp2/GameEffects/Effects/AdjustInquisitionStartCharges.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23a5500
const char * AdjustInquisitionStartCharges::GetTypeName() {
    /* XP2 assembly
    0x23a5500: lea    rax,[rip+0xaf8ea6]        # 2e9e3ad <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8c7d>
    0x23a5507: ret
    */
    xp2::unimplemented(0x23a5500);
}

// XP2 pending 0x23a5510
void AdjustInquisitionStartCharges::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a5510: ret
    */
    xp2::unimplemented(0x23a5510);
}

// XP2 pending 0x2435ed0
AdjustInquisitionStartCharges::~AdjustInquisitionStartCharges() {
    /* XP2 assembly
    0x2435ed0: push   rbx
    0x2435ed1: mov    rbx,rdi
    0x2435ed4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2435ed9: mov    rdi,rbx
    0x2435edc: pop    rbx
    0x2435edd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2435ed0);
}

// XP2 pending 0x2583fd0
AdjustInquisitionStartCharges::AdjustInquisitionStartCharges() {
    /* XP2 assembly
    0x2583fd0: push   rbx
    0x2583fd1: mov    rbx,rdi
    0x2583fd4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2583fd9: mov    rax,QWORD PTR [rip+0x159a088]        # 3b1e068 <vtable for GameEffects::Effects::AdjustInquisitionStartCharges+0xcc410>
    0x2583fe0: add    rax,0x10
    0x2583fe4: mov    QWORD PTR [rbx],rax
    0x2583fe7: pop    rbx
    0x2583fe8: ret
    */
    xp2::unimplemented(0x2583fd0);
}

} // namespace xp2::GameEffects::Effects
