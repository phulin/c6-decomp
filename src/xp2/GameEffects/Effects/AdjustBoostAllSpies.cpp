#include "xp2/GameEffects/Effects/AdjustBoostAllSpies.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23ce190
const char * AdjustBoostAllSpies::GetTypeName() {
    /* XP2 assembly
    0x23ce190: lea    rax,[rip+0xad4010]        # 2ea21a7 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xca77>
    0x23ce197: ret
    */
    xp2::unimplemented(0x23ce190);
}

// XP2 pending 0x23ce1a0
void AdjustBoostAllSpies::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23ce1a0: ret
    */
    xp2::unimplemented(0x23ce1a0);
}

// XP2 pending 0x2437510
AdjustBoostAllSpies::~AdjustBoostAllSpies() {
    /* XP2 assembly
    0x2437510: push   rbx
    0x2437511: mov    rbx,rdi
    0x2437514: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437519: mov    rdi,rbx
    0x243751c: pop    rbx
    0x243751d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2437510);
}

// XP2 pending 0x25e79e0
AdjustBoostAllSpies::AdjustBoostAllSpies() {
    /* XP2 assembly
    0x25e79e0: push   rbx
    0x25e79e1: mov    rbx,rdi
    0x25e79e4: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x25e79e9: mov    rax,QWORD PTR [rip+0x152a1c0]        # 3b11bb0 <vtable for GameEffects::Effects::AdjustBoostAllSpies+0xb9628>
    0x25e79f0: add    rax,0x10
    0x25e79f4: mov    QWORD PTR [rbx],rax
    0x25e79f7: pop    rbx
    0x25e79f8: ret
    */
    xp2::unimplemented(0x25e79e0);
}

} // namespace xp2::GameEffects::Effects
