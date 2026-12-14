#include "xp2/GameEffects/Effects/AdjustWonderYieldChange.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x235cc90
const char * AdjustWonderYieldChange::GetTypeName() {
    /* XP2 assembly
    0x235cc90: lea    rax,[rip+0xb3ca5a]        # 2e996f1 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3fc1>
    0x235cc97: ret
    */
    xp2::unimplemented(0x235cc90);
}

// XP2 pending 0x235cca0
void AdjustWonderYieldChange::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x235cca0: ret
    */
    xp2::unimplemented(0x235cca0);
}

// XP2 pending 0x2433900
AdjustWonderYieldChange::~AdjustWonderYieldChange() {
    /* XP2 assembly
    0x2433900: push   rbx
    0x2433901: mov    rbx,rdi
    0x2433904: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2433909: mov    rdi,rbx
    0x243390c: pop    rbx
    0x243390d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2433900);
}

// XP2 pending 0x24ce120
AdjustWonderYieldChange::AdjustWonderYieldChange() {
    /* XP2 assembly
    0x24ce120: push   rbx
    0x24ce121: mov    rbx,rdi
    0x24ce124: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24ce129: mov    rax,QWORD PTR [rip+0x163fc40]        # 3b0dd70 <vtable for GameEffects::Effects::AdjustWonderYieldChange+0xc8a48>
    0x24ce130: add    rax,0x10
    0x24ce134: mov    QWORD PTR [rbx],rax
    0x24ce137: pop    rbx
    0x24ce138: ret
    */
    xp2::unimplemented(0x24ce120);
}

} // namespace xp2::GameEffects::Effects
