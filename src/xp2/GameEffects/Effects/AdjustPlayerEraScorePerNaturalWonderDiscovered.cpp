#include "xp2/GameEffects/Effects/AdjustPlayerEraScorePerNaturalWonderDiscovered.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23a6d90
const char * AdjustPlayerEraScorePerNaturalWonderDiscovered::GetTypeName() {
    /* XP2 assembly
    0x23a6d90: lea    rax,[rip+0xaf7a90]        # 2e9e827 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x90f7>
    0x23a6d97: ret
    */
    xp2::unimplemented(0x23a6d90);
}

// XP2 pending 0x23a6da0
void AdjustPlayerEraScorePerNaturalWonderDiscovered::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a6da0: ret
    */
    xp2::unimplemented(0x23a6da0);
}

// XP2 pending 0x2436190
AdjustPlayerEraScorePerNaturalWonderDiscovered::~AdjustPlayerEraScorePerNaturalWonderDiscovered() {
    /* XP2 assembly
    0x2436190: push   rbx
    0x2436191: mov    rbx,rdi
    0x2436194: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2436199: mov    rdi,rbx
    0x243619c: pop    rbx
    0x243619d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2436190);
}

// XP2 pending 0x258b610
AdjustPlayerEraScorePerNaturalWonderDiscovered::AdjustPlayerEraScorePerNaturalWonderDiscovered() {
    /* XP2 assembly
    0x258b610: push   rbx
    0x258b611: mov    rbx,rdi
    0x258b614: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x258b619: mov    rax,QWORD PTR [rip+0x157db88]        # 3b091a8 <vtable for GameEffects::Effects::AdjustPlayerEraScorePerNaturalWonderDiscovered+0xb6790>
    0x258b620: add    rax,0x10
    0x258b624: mov    QWORD PTR [rbx],rax
    0x258b627: pop    rbx
    0x258b628: ret
    */
    xp2::unimplemented(0x258b610);
}

} // namespace xp2::GameEffects::Effects
