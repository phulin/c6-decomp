#include "xp2/GameEffects/Effects/AdjustUnitHealingModifiers.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2358160
const char * AdjustUnitHealingModifiers::GetTypeName() {
    /* XP2 assembly
    0x2358160: lea    rax,[rip+0xb40de8]        # 2e98f4f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x381f>
    0x2358167: ret
    */
    xp2::unimplemented(0x2358160);
}

// XP2 pending 0x2358170
void AdjustUnitHealingModifiers::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2358170: ret
    */
    xp2::unimplemented(0x2358170);
}

// XP2 pending 0x2433100
AdjustUnitHealingModifiers::~AdjustUnitHealingModifiers() {
    /* XP2 assembly
    0x2433100: push   rbx
    0x2433101: mov    rbx,rdi
    0x2433104: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2433109: mov    rdi,rbx
    0x243310c: pop    rbx
    0x243310d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2433100);
}

// XP2 pending 0x24bc830
AdjustUnitHealingModifiers::AdjustUnitHealingModifiers() {
    /* XP2 assembly
    0x24bc830: push   rbx
    0x24bc831: mov    rbx,rdi
    0x24bc834: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24bc839: mov    rax,QWORD PTR [rip+0x16590d0]        # 3b15910 <vtable for GameEffects::Effects::AdjustUnitHealingModifiers+0xd2658>
    0x24bc840: add    rax,0x10
    0x24bc844: mov    QWORD PTR [rbx],rax
    0x24bc847: pop    rbx
    0x24bc848: ret
    */
    xp2::unimplemented(0x24bc830);
}

} // namespace xp2::GameEffects::Effects
