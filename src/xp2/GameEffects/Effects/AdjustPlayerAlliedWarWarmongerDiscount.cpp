#include "xp2/GameEffects/Effects/AdjustPlayerAlliedWarWarmongerDiscount.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x234dfc0
const char * AdjustPlayerAlliedWarWarmongerDiscount::GetTypeName() {
    /* XP2 assembly
    0x234dfc0: lea    rax,[rip+0xb49e95]        # 2e97e5c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x272c>
    0x234dfc7: ret
    */
    xp2::unimplemented(0x234dfc0);
}

// XP2 pending 0x234dfd0
void AdjustPlayerAlliedWarWarmongerDiscount::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234dfd0: ret
    */
    xp2::unimplemented(0x234dfd0);
}

// XP2 pending 0x2431f80
AdjustPlayerAlliedWarWarmongerDiscount::~AdjustPlayerAlliedWarWarmongerDiscount() {
    /* XP2 assembly
    0x2431f80: push   rbx
    0x2431f81: mov    rbx,rdi
    0x2431f84: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431f89: mov    rdi,rbx
    0x2431f8c: pop    rbx
    0x2431f8d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2431f80);
}

// XP2 pending 0x24926a0
AdjustPlayerAlliedWarWarmongerDiscount::AdjustPlayerAlliedWarWarmongerDiscount() {
    /* XP2 assembly
    0x24926a0: push   rbx
    0x24926a1: mov    rbx,rdi
    0x24926a4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24926a9: mov    rax,QWORD PTR [rip+0x1679e80]        # 3b0c530 <vtable for GameEffects::Effects::AdjustPlayerAlliedWarWarmongerDiscount+0xcdf18>
    0x24926b0: add    rax,0x10
    0x24926b4: mov    QWORD PTR [rbx],rax
    0x24926b7: pop    rbx
    0x24926b8: ret
    */
    xp2::unimplemented(0x24926a0);
}

} // namespace xp2::GameEffects::Effects
