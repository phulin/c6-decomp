#include "xp2/GameEffects/Effects/AdjustPlayerCapital.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23d3180
const char * AdjustPlayerCapital::GetTypeName() {
    /* XP2 assembly
    0x23d3180: lea    rax,[rip+0xacfefd]        # 2ea3084 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xd954>
    0x23d3187: ret
    */
    xp2::unimplemented(0x23d3180);
}

// XP2 pending 0x23d3190
void AdjustPlayerCapital::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d3190: ret
    */
    xp2::unimplemented(0x23d3190);
}

// XP2 pending 0x2437d60
AdjustPlayerCapital::~AdjustPlayerCapital() {
    /* XP2 assembly
    0x2437d60: push   rbx
    0x2437d61: mov    rbx,rdi
    0x2437d64: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437d69: mov    rdi,rbx
    0x2437d6c: pop    rbx
    0x2437d6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2437d60);
}

// XP2 pending 0x25fd9d0
AdjustPlayerCapital::AdjustPlayerCapital() {
    /* XP2 assembly
    0x25fd9d0: push   rbx
    0x25fd9d1: mov    rbx,rdi
    0x25fd9d4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x25fd9d9: mov    rax,QWORD PTR [rip+0x150faf8]        # 3b0d4d8 <vtable for GameEffects::Effects::AdjustPlayerCapital+0xb26d0>
    0x25fd9e0: add    rax,0x10
    0x25fd9e4: mov    QWORD PTR [rbx],rax
    0x25fd9e7: pop    rbx
    0x25fd9e8: ret
    */
    xp2::unimplemented(0x25fd9d0);
}

} // namespace xp2::GameEffects::Effects
