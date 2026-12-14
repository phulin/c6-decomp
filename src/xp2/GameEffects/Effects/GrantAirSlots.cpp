#include "xp2/GameEffects/Effects/GrantAirSlots.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23699e0
const char * GrantAirSlots::GetTypeName() {
    /* XP2 assembly
    0x23699e0: lea    rax,[rip+0xb313ea]        # 2e9add1 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x56a1>
    0x23699e7: ret
    */
    xp2::unimplemented(0x23699e0);
}

// XP2 pending 0x23699f0
void GrantAirSlots::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23699f0: ret
    */
    xp2::unimplemented(0x23699f0);
}

// XP2 pending 0x2434350
GrantAirSlots::~GrantAirSlots() {
    /* XP2 assembly
    0x2434350: push   rbx
    0x2434351: mov    rbx,rdi
    0x2434354: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2434359: mov    rdi,rbx
    0x243435c: pop    rbx
    0x243435d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2434350);
}

// XP2 pending 0x24e1f00
GrantAirSlots::GrantAirSlots() {
    /* XP2 assembly
    0x24e1f00: push   rbx
    0x24e1f01: mov    rbx,rdi
    0x24e1f04: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24e1f09: mov    rax,QWORD PTR [rip+0x1632650]        # 3b14560 <vtable for GameEffects::Effects::GrantAirSlots+0xcc9c8>
    0x24e1f10: add    rax,0x10
    0x24e1f14: mov    QWORD PTR [rbx],rax
    0x24e1f17: pop    rbx
    0x24e1f18: ret
    */
    xp2::unimplemented(0x24e1f00);
}

} // namespace xp2::GameEffects::Effects
