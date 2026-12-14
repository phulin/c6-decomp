#include "xp2/GameEffects/Effects/AdjustPlayerEraScorePerGreatPersonEarned.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23a6b30
const char * AdjustPlayerEraScorePerGreatPersonEarned::GetTypeName() {
    /* XP2 assembly
    0x23a6b30: lea    rax,[rip+0xaf7c76]        # 2e9e7ad <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x907d>
    0x23a6b37: ret
    */
    xp2::unimplemented(0x23a6b30);
}

// XP2 pending 0x23a6b40
void AdjustPlayerEraScorePerGreatPersonEarned::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a6b40: ret
    */
    xp2::unimplemented(0x23a6b40);
}

// XP2 pending 0x2436150
AdjustPlayerEraScorePerGreatPersonEarned::~AdjustPlayerEraScorePerGreatPersonEarned() {
    /* XP2 assembly
    0x2436150: push   rbx
    0x2436151: mov    rbx,rdi
    0x2436154: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2436159: mov    rdi,rbx
    0x243615c: pop    rbx
    0x243615d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2436150);
}

// XP2 pending 0x258ab50
AdjustPlayerEraScorePerGreatPersonEarned::AdjustPlayerEraScorePerGreatPersonEarned() {
    /* XP2 assembly
    0x258ab50: push   rbx
    0x258ab51: mov    rbx,rdi
    0x258ab54: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x258ab59: mov    rax,QWORD PTR [rip+0x15934a8]        # 3b1e008 <vtable for GameEffects::Effects::AdjustPlayerEraScorePerGreatPersonEarned+0xcb730>
    0x258ab60: add    rax,0x10
    0x258ab64: mov    QWORD PTR [rbx],rax
    0x258ab67: pop    rbx
    0x258ab68: ret
    */
    xp2::unimplemented(0x258ab50);
}

} // namespace xp2::GameEffects::Effects
