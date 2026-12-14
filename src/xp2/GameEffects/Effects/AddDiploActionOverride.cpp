#include "xp2/GameEffects/Effects/AddDiploActionOverride.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23a09f0
const char * AddDiploActionOverride::GetTypeName() {
    /* XP2 assembly
    0x23a09f0: lea    rax,[rip+0xafd0c8]        # 2e9dabf <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x838f>
    0x23a09f7: ret
    */
    xp2::unimplemented(0x23a09f0);
}

// XP2 pending 0x23a0a00
void AddDiploActionOverride::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a0a00: ret
    */
    xp2::unimplemented(0x23a0a00);
}

// XP2 pending 0x2435750
AddDiploActionOverride::~AddDiploActionOverride() {
    /* XP2 assembly
    0x2435750: push   rbx
    0x2435751: mov    rbx,rdi
    0x2435754: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2435759: mov    rdi,rbx
    0x243575c: pop    rbx
    0x243575d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2435750);
}

// XP2 pending 0x2571c00
AddDiploActionOverride::AddDiploActionOverride() {
    /* XP2 assembly
    0x2571c00: push   rbx
    0x2571c01: mov    rbx,rdi
    0x2571c04: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2571c09: mov    rax,QWORD PTR [rip+0x15a0328]        # 3b11f38 <vtable for GameEffects::Effects::AddDiploActionOverride+0xc2480>
    0x2571c10: add    rax,0x10
    0x2571c14: mov    QWORD PTR [rbx],rax
    0x2571c17: pop    rbx
    0x2571c18: ret
    */
    xp2::unimplemented(0x2571c00);
}

} // namespace xp2::GameEffects::Effects
