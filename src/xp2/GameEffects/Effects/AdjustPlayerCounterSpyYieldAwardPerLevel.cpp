#include "xp2/GameEffects/Effects/AdjustPlayerCounterSpyYieldAwardPerLevel.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x234e360
const char * AdjustPlayerCounterSpyYieldAwardPerLevel::GetTypeName() {
    /* XP2 assembly
    0x234e360: lea    rax,[rip+0xb49b68]        # 2e97ecf <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x279f>
    0x234e367: ret
    */
    xp2::unimplemented(0x234e360);
}

// XP2 pending 0x234e370
void AdjustPlayerCounterSpyYieldAwardPerLevel::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234e370: ret
    */
    xp2::unimplemented(0x234e370);
}

// XP2 pending 0x2432000
AdjustPlayerCounterSpyYieldAwardPerLevel::~AdjustPlayerCounterSpyYieldAwardPerLevel() {
    /* XP2 assembly
    0x2432000: push   rbx
    0x2432001: mov    rbx,rdi
    0x2432004: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432009: mov    rdi,rbx
    0x243200c: pop    rbx
    0x243200d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2432000);
}

// XP2 pending 0x2493c20
AdjustPlayerCounterSpyYieldAwardPerLevel::AdjustPlayerCounterSpyYieldAwardPerLevel() {
    /* XP2 assembly
    0x2493c20: push   rbx
    0x2493c21: mov    rbx,rdi
    0x2493c24: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2493c29: mov    rax,QWORD PTR [rip+0x1685040]        # 3b18c70 <vtable for GameEffects::Effects::AdjustPlayerCounterSpyYieldAwardPerLevel+0xda3d8>
    0x2493c30: add    rax,0x10
    0x2493c34: mov    QWORD PTR [rbx],rax
    0x2493c37: pop    rbx
    0x2493c38: ret
    */
    xp2::unimplemented(0x2493c20);
}

} // namespace xp2::GameEffects::Effects
