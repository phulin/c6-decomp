#include "xp2/GameEffects/Effects/AdjustUnitFaithOnDistrictPlunder.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23a9430
const char * AdjustUnitFaithOnDistrictPlunder::GetTypeName() {
    /* XP2 assembly
    0x23a9430: lea    rax,[rip+0xaf5a2f]        # 2e9ee66 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9736>
    0x23a9437: ret
    */
    xp2::unimplemented(0x23a9430);
}

// XP2 pending 0x23a9440
void AdjustUnitFaithOnDistrictPlunder::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a9440: ret
    */
    xp2::unimplemented(0x23a9440);
}

// XP2 pending 0x2436540
AdjustUnitFaithOnDistrictPlunder::~AdjustUnitFaithOnDistrictPlunder() {
    /* XP2 assembly
    0x2436540: push   rbx
    0x2436541: mov    rbx,rdi
    0x2436544: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2436549: mov    rdi,rbx
    0x243654c: pop    rbx
    0x243654d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2436540);
}

// XP2 pending 0x2594de0
AdjustUnitFaithOnDistrictPlunder::AdjustUnitFaithOnDistrictPlunder() {
    /* XP2 assembly
    0x2594de0: push   rbx
    0x2594de1: mov    rbx,rdi
    0x2594de4: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x2594de9: mov    rax,QWORD PTR [rip+0x1574d98]        # 3b09b88 <vtable for GameEffects::Effects::AdjustUnitFaithOnDistrictPlunder+0xb5fe0>
    0x2594df0: add    rax,0x10
    0x2594df4: mov    QWORD PTR [rbx],rax
    0x2594df7: pop    rbx
    0x2594df8: ret
    */
    xp2::unimplemented(0x2594de0);
}

} // namespace xp2::GameEffects::Effects
