#include "xp2/GameEffects/Effects/AdjustIgnoreIdentityPressure.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23d1af0
const char * AdjustIgnoreIdentityPressure::GetTypeName() {
    /* XP2 assembly
    0x23d1af0: lea    rax,[rip+0xad1183]        # 2ea2c7a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xd54a>
    0x23d1af7: ret
    */
    xp2::unimplemented(0x23d1af0);
}

// XP2 pending 0x23d1b00
void AdjustIgnoreIdentityPressure::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d1b00: ret
    */
    xp2::unimplemented(0x23d1b00);
}

// XP2 pending 0x2437b00
AdjustIgnoreIdentityPressure::~AdjustIgnoreIdentityPressure() {
    /* XP2 assembly
    0x2437b00: push   rbx
    0x2437b01: mov    rbx,rdi
    0x2437b04: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437b09: mov    rdi,rbx
    0x2437b0c: pop    rbx
    0x2437b0d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2437b00);
}

// XP2 pending 0x25f73d0
AdjustIgnoreIdentityPressure::AdjustIgnoreIdentityPressure() {
    /* XP2 assembly
    0x25f73d0: push   rbx
    0x25f73d1: mov    rbx,rdi
    0x25f73d4: call   1f7ee20 <GameEffects::Effects::GovernorEffect::GovernorEffect()@plt>
    0x25f73d9: mov    rax,QWORD PTR [rip+0x15260e8]        # 3b1d4c8 <vtable for GameEffects::Effects::AdjustIgnoreIdentityPressure+0xc32a0>
    0x25f73e0: add    rax,0x10
    0x25f73e4: mov    QWORD PTR [rbx],rax
    0x25f73e7: pop    rbx
    0x25f73e8: ret
    */
    xp2::unimplemented(0x25f73d0);
}

} // namespace xp2::GameEffects::Effects
