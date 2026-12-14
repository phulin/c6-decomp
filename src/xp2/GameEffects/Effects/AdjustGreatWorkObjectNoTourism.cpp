#include "xp2/GameEffects/Effects/AdjustGreatWorkObjectNoTourism.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23d12a0
const char * AdjustGreatWorkObjectNoTourism::GetTypeName() {
    /* XP2 assembly
    0x23d12a0: lea    rax,[rip+0xad18dc]        # 2ea2b83 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xd453>
    0x23d12a7: ret
    */
    xp2::unimplemented(0x23d12a0);
}

// XP2 pending 0x23d12b0
void AdjustGreatWorkObjectNoTourism::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d12b0: ret
    */
    xp2::unimplemented(0x23d12b0);
}

// XP2 pending 0x2437a40
AdjustGreatWorkObjectNoTourism::~AdjustGreatWorkObjectNoTourism() {
    /* XP2 assembly
    0x2437a40: push   rbx
    0x2437a41: mov    rbx,rdi
    0x2437a44: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437a49: mov    rdi,rbx
    0x2437a4c: pop    rbx
    0x2437a4d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2437a40);
}

// XP2 pending 0x25f5310
AdjustGreatWorkObjectNoTourism::AdjustGreatWorkObjectNoTourism() {
    /* XP2 assembly
    0x25f5310: push   rbx
    0x25f5311: mov    rbx,rdi
    0x25f5314: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x25f5319: mov    rax,QWORD PTR [rip+0x151e5f8]        # 3b13918 <vtable for GameEffects::Effects::AdjustGreatWorkObjectNoTourism+0xb9ab0>
    0x25f5320: add    rax,0x10
    0x25f5324: mov    QWORD PTR [rbx],rax
    0x25f5327: pop    rbx
    0x25f5328: ret
    */
    xp2::unimplemented(0x25f5310);
}

} // namespace xp2::GameEffects::Effects
