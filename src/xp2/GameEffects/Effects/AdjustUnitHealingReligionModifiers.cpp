#include "xp2/GameEffects/Effects/AdjustUnitHealingReligionModifiers.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23583f0
const char * AdjustUnitHealingReligionModifiers::GetTypeName() {
    /* XP2 assembly
    0x23583f0: lea    rax,[rip+0xb40b7d]        # 2e98f74 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3844>
    0x23583f7: ret
    */
    xp2::unimplemented(0x23583f0);
}

// XP2 pending 0x2358400
void AdjustUnitHealingReligionModifiers::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2358400: ret
    */
    xp2::unimplemented(0x2358400);
}

// XP2 pending 0x2433120
AdjustUnitHealingReligionModifiers::~AdjustUnitHealingReligionModifiers() {
    /* XP2 assembly
    0x2433120: push   rbx
    0x2433121: mov    rbx,rdi
    0x2433124: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2433129: mov    rdi,rbx
    0x243312c: pop    rbx
    0x243312d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2433120);
}

// XP2 pending 0x24bcd90
AdjustUnitHealingReligionModifiers::AdjustUnitHealingReligionModifiers() {
    /* XP2 assembly
    0x24bcd90: push   rbx
    0x24bcd91: mov    rbx,rdi
    0x24bcd94: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24bcd99: mov    rax,QWORD PTR [rip+0x1654078]        # 3b10e18 <vtable for GameEffects::Effects::AdjustUnitHealingReligionModifiers+0xcdac0>
    0x24bcda0: add    rax,0x10
    0x24bcda4: mov    QWORD PTR [rbx],rax
    0x24bcda7: pop    rbx
    0x24bcda8: ret
    */
    xp2::unimplemented(0x24bcd90);
}

} // namespace xp2::GameEffects::Effects
