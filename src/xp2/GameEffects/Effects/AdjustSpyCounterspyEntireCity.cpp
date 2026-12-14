#include "xp2/GameEffects/Effects/AdjustSpyCounterspyEntireCity.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23d6d20
const char * AdjustSpyCounterspyEntireCity::GetTypeName() {
    /* XP2 assembly
    0x23d6d20: lea    rax,[rip+0xacccd0]        # 2ea39f7 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe2c7>
    0x23d6d27: ret
    */
    xp2::unimplemented(0x23d6d20);
}

// XP2 pending 0x23d6d30
void AdjustSpyCounterspyEntireCity::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d6d30: ret
    */
    xp2::unimplemented(0x23d6d30);
}

// XP2 pending 0x2438340
AdjustSpyCounterspyEntireCity::~AdjustSpyCounterspyEntireCity() {
    /* XP2 assembly
    0x2438340: push   rbx
    0x2438341: mov    rbx,rdi
    0x2438344: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2438349: mov    rdi,rbx
    0x243834c: pop    rbx
    0x243834d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2438340);
}

// XP2 pending 0x260d280
AdjustSpyCounterspyEntireCity::AdjustSpyCounterspyEntireCity() {
    /* XP2 assembly
    0x260d280: push   rbx
    0x260d281: mov    rbx,rdi
    0x260d284: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x260d289: mov    rax,QWORD PTR [rip+0x14fe900]        # 3b0bb90 <vtable for GameEffects::Effects::AdjustSpyCounterspyEntireCity+0xaf0a8>
    0x260d290: add    rax,0x10
    0x260d294: mov    QWORD PTR [rbx],rax
    0x260d297: pop    rbx
    0x260d298: ret
    */
    xp2::unimplemented(0x260d280);
}

} // namespace xp2::GameEffects::Effects
