#include "xp2/GameEffects/Effects/AdjustUnitNoReductionForDamage.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2359d00
const char * AdjustUnitNoReductionForDamage::GetTypeName() {
    /* XP2 assembly
    0x2359d00: lea    rax,[rip+0xb3f580]        # 2e99287 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3b57>
    0x2359d07: ret
    */
    xp2::unimplemented(0x2359d00);
}

// XP2 pending 0x2359d10
void AdjustUnitNoReductionForDamage::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2359d10: ret
    */
    xp2::unimplemented(0x2359d10);
}

// XP2 pending 0x2433430
AdjustUnitNoReductionForDamage::~AdjustUnitNoReductionForDamage() {
    /* XP2 assembly
    0x2433430: push   rbx
    0x2433431: mov    rbx,rdi
    0x2433434: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2433439: mov    rdi,rbx
    0x243343c: pop    rbx
    0x243343d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2433430);
}

// XP2 pending 0x24c3920
AdjustUnitNoReductionForDamage::AdjustUnitNoReductionForDamage() {
    /* XP2 assembly
    0x24c3920: push   rbx
    0x24c3921: mov    rbx,rdi
    0x24c3924: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24c3929: mov    rax,QWORD PTR [rip+0x164e028]        # 3b11958 <vtable for GameEffects::Effects::AdjustUnitNoReductionForDamage+0xcd980>
    0x24c3930: add    rax,0x10
    0x24c3934: mov    QWORD PTR [rbx],rax
    0x24c3937: pop    rbx
    0x24c3938: ret
    */
    xp2::unimplemented(0x24c3920);
}

} // namespace xp2::GameEffects::Effects
