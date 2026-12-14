#include "xp2/GameEffects/Effects/AdjustPlayerAddChopYield.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23d2440
const char * AdjustPlayerAddChopYield::GetTypeName() {
    /* XP2 assembly
    0x23d2440: lea    rax,[rip+0xad0964]        # 2ea2dab <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xd67b>
    0x23d2447: ret
    */
    xp2::unimplemented(0x23d2440);
}

// XP2 pending 0x23d2450
void AdjustPlayerAddChopYield::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d2450: ret
    */
    xp2::unimplemented(0x23d2450);
}

// XP2 pending 0x2437c00
AdjustPlayerAddChopYield::~AdjustPlayerAddChopYield() {
    /* XP2 assembly
    0x2437c00: push   rbx
    0x2437c01: mov    rbx,rdi
    0x2437c04: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437c09: mov    rdi,rbx
    0x2437c0c: pop    rbx
    0x2437c0d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2437c00);
}

// XP2 pending 0x25f9ed0
AdjustPlayerAddChopYield::AdjustPlayerAddChopYield() {
    /* XP2 assembly
    0x25f9ed0: push   rbx
    0x25f9ed1: mov    rbx,rdi
    0x25f9ed4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x25f9ed9: mov    rax,QWORD PTR [rip+0x150eef0]        # 3b08dd0 <vtable for GameEffects::Effects::AdjustPlayerAddChopYield+0xae6a8>
    0x25f9ee0: add    rax,0x10
    0x25f9ee4: mov    QWORD PTR [rbx],rax
    0x25f9ee7: pop    rbx
    0x25f9ee8: ret
    */
    xp2::unimplemented(0x25f9ed0);
}

} // namespace xp2::GameEffects::Effects
