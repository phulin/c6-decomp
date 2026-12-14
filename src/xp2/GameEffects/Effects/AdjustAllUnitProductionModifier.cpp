#include "xp2/GameEffects/Effects/AdjustAllUnitProductionModifier.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23a1960
const char * AdjustAllUnitProductionModifier::GetTypeName() {
    /* XP2 assembly
    0x23a1960: lea    rax,[rip+0xafc3ae]        # 2e9dd15 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x85e5>
    0x23a1967: ret
    */
    xp2::unimplemented(0x23a1960);
}

// XP2 pending 0x23a1970
void AdjustAllUnitProductionModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a1970: ret
    */
    xp2::unimplemented(0x23a1970);
}

// XP2 pending 0x2435850
AdjustAllUnitProductionModifier::~AdjustAllUnitProductionModifier() {
    /* XP2 assembly
    0x2435850: push   rbx
    0x2435851: mov    rbx,rdi
    0x2435854: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2435859: mov    rdi,rbx
    0x243585c: pop    rbx
    0x243585d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2435850);
}

// XP2 pending 0x25746d0
AdjustAllUnitProductionModifier::AdjustAllUnitProductionModifier() {
    /* XP2 assembly
    0x25746d0: push   rbx
    0x25746d1: mov    rbx,rdi
    0x25746d4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x25746d9: mov    rax,QWORD PTR [rip+0x1593a38]        # 3b08118 <vtable for GameEffects::Effects::AdjustAllUnitProductionModifier+0xb8160>
    0x25746e0: add    rax,0x10
    0x25746e4: mov    QWORD PTR [rbx],rax
    0x25746e7: pop    rbx
    0x25746e8: ret
    */
    xp2::unimplemented(0x25746d0);
}

} // namespace xp2::GameEffects::Effects
