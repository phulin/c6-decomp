#include "xp2/GameEffects/Effects/AdjustPlayerEraScorePerContinentDiscovered.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23a6410
const char * AdjustPlayerEraScorePerContinentDiscovered::GetTypeName() {
    /* XP2 assembly
    0x23a6410: lea    rax,[rip+0xaf8255]        # 2e9e66c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8f3c>
    0x23a6417: ret
    */
    xp2::unimplemented(0x23a6410);
}

// XP2 pending 0x23a6420
void AdjustPlayerEraScorePerContinentDiscovered::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a6420: ret
    */
    xp2::unimplemented(0x23a6420);
}

// XP2 pending 0x2436090
AdjustPlayerEraScorePerContinentDiscovered::~AdjustPlayerEraScorePerContinentDiscovered() {
    /* XP2 assembly
    0x2436090: push   rbx
    0x2436091: mov    rbx,rdi
    0x2436094: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2436099: mov    rdi,rbx
    0x243609c: pop    rbx
    0x243609d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2436090);
}

// XP2 pending 0x2588b10
AdjustPlayerEraScorePerContinentDiscovered::AdjustPlayerEraScorePerContinentDiscovered() {
    /* XP2 assembly
    0x2588b10: push   rbx
    0x2588b11: mov    rbx,rdi
    0x2588b14: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2588b19: mov    rax,QWORD PTR [rip+0x158b8b8]        # 3b143d8 <vtable for GameEffects::Effects::AdjustPlayerEraScorePerContinentDiscovered+0xc1ec0>
    0x2588b20: add    rax,0x10
    0x2588b24: mov    QWORD PTR [rbx],rax
    0x2588b27: pop    rbx
    0x2588b28: ret
    */
    xp2::unimplemented(0x2588b10);
}

} // namespace xp2::GameEffects::Effects
