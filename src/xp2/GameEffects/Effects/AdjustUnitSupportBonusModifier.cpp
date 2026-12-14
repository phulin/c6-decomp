#include "xp2/GameEffects/Effects/AdjustUnitSupportBonusModifier.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x235b850
const char * AdjustUnitSupportBonusModifier::GetTypeName() {
    /* XP2 assembly
    0x235b850: lea    rax,[rip+0xb3dc34]        # 2e9948b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3d5b>
    0x235b857: ret
    */
    xp2::unimplemented(0x235b850);
}

// XP2 pending 0x235b860
void AdjustUnitSupportBonusModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x235b860: ret
    */
    xp2::unimplemented(0x235b860);
}

// XP2 pending 0x2433750
AdjustUnitSupportBonusModifier::~AdjustUnitSupportBonusModifier() {
    /* XP2 assembly
    0x2433750: push   rbx
    0x2433751: mov    rbx,rdi
    0x2433754: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2433759: mov    rdi,rbx
    0x243375c: pop    rbx
    0x243375d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2433750);
}

// XP2 pending 0x24ca070
AdjustUnitSupportBonusModifier::AdjustUnitSupportBonusModifier() {
    /* XP2 assembly
    0x24ca070: push   rbx
    0x24ca071: mov    rbx,rdi
    0x24ca074: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24ca079: mov    rax,QWORD PTR [rip+0x1640588]        # 3b0a608 <vtable for GameEffects::Effects::AdjustUnitSupportBonusModifier+0xc5a60>
    0x24ca080: add    rax,0x10
    0x24ca084: mov    QWORD PTR [rbx],rax
    0x24ca087: pop    rbx
    0x24ca088: ret
    */
    xp2::unimplemented(0x24ca070);
}

} // namespace xp2::GameEffects::Effects
