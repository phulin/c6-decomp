#include "xp2/GameEffects/Effects/AdjustPlayerPolicyFavor.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23d3fd0
const char * AdjustPlayerPolicyFavor::GetTypeName() {
    /* XP2 assembly
    0x23d3fd0: lea    rax,[rip+0xacf26b]        # 2ea3242 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xdb12>
    0x23d3fd7: ret
    */
    xp2::unimplemented(0x23d3fd0);
}

// XP2 pending 0x23d3fe0
void AdjustPlayerPolicyFavor::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d3fe0: ret
    */
    xp2::unimplemented(0x23d3fe0);
}

// XP2 pending 0x2437f00
AdjustPlayerPolicyFavor::~AdjustPlayerPolicyFavor() {
    /* XP2 assembly
    0x2437f00: push   rbx
    0x2437f01: mov    rbx,rdi
    0x2437f04: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437f09: mov    rdi,rbx
    0x2437f0c: pop    rbx
    0x2437f0d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2437f00);
}

// XP2 pending 0x2601b10
AdjustPlayerPolicyFavor::AdjustPlayerPolicyFavor() {
    /* XP2 assembly
    0x2601b10: push   rbx
    0x2601b11: mov    rbx,rdi
    0x2601b14: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2601b19: mov    rax,QWORD PTR [rip+0x151ebe0]        # 3b20700 <vtable for GameEffects::Effects::AdjustPlayerPolicyFavor+0xc5158>
    0x2601b20: add    rax,0x10
    0x2601b24: mov    QWORD PTR [rbx],rax
    0x2601b27: pop    rbx
    0x2601b28: ret
    */
    xp2::unimplemented(0x2601b10);
}

} // namespace xp2::GameEffects::Effects
