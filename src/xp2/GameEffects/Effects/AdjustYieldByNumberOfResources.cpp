#include "xp2/GameEffects/Effects/AdjustYieldByNumberOfResources.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x235cdb0
const char * AdjustYieldByNumberOfResources::GetTypeName() {
    /* XP2 assembly
    0x235cdb0: lea    rax,[rip+0xb3c95c]        # 2e99713 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3fe3>
    0x235cdb7: ret
    */
    xp2::unimplemented(0x235cdb0);
}

// XP2 pending 0x235cdc0
void AdjustYieldByNumberOfResources::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x235cdc0: ret
    */
    xp2::unimplemented(0x235cdc0);
}

// XP2 pending 0x2433920
AdjustYieldByNumberOfResources::~AdjustYieldByNumberOfResources() {
    /* XP2 assembly
    0x2433920: push   rbx
    0x2433921: mov    rbx,rdi
    0x2433924: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2433929: mov    rdi,rbx
    0x243392c: pop    rbx
    0x243392d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2433920);
}

// XP2 pending 0x24ce680
AdjustYieldByNumberOfResources::AdjustYieldByNumberOfResources() {
    /* XP2 assembly
    0x24ce680: push   rbx
    0x24ce681: mov    rbx,rdi
    0x24ce684: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24ce689: mov    rax,QWORD PTR [rip+0x163b8f8]        # 3b09f88 <vtable for GameEffects::Effects::AdjustYieldByNumberOfResources+0xc4bc0>
    0x24ce690: add    rax,0x10
    0x24ce694: mov    QWORD PTR [rbx],rax
    0x24ce697: pop    rbx
    0x24ce698: ret
    */
    xp2::unimplemented(0x24ce680);
}

} // namespace xp2::GameEffects::Effects
