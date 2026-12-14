#include "xp2/GameEffects/Effects/AdjustPlayerEraScorePerNonBarbarianUnitSeaKilled.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23a6ec0
const char * AdjustPlayerEraScorePerNonBarbarianUnitSeaKilled::GetTypeName() {
    /* XP2 assembly
    0x23a6ec0: lea    rax,[rip+0xaf799d]        # 2e9e864 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9134>
    0x23a6ec7: ret
    */
    xp2::unimplemented(0x23a6ec0);
}

// XP2 pending 0x23a6ed0
void AdjustPlayerEraScorePerNonBarbarianUnitSeaKilled::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a6ed0: ret
    */
    xp2::unimplemented(0x23a6ed0);
}

// XP2 pending 0x24361b0
AdjustPlayerEraScorePerNonBarbarianUnitSeaKilled::~AdjustPlayerEraScorePerNonBarbarianUnitSeaKilled() {
    /* XP2 assembly
    0x24361b0: push   rbx
    0x24361b1: mov    rbx,rdi
    0x24361b4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24361b9: mov    rdi,rbx
    0x24361bc: pop    rbx
    0x24361bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24361b0);
}

// XP2 pending 0x258bb70
AdjustPlayerEraScorePerNonBarbarianUnitSeaKilled::AdjustPlayerEraScorePerNonBarbarianUnitSeaKilled() {
    /* XP2 assembly
    0x258bb70: push   rbx
    0x258bb71: mov    rbx,rdi
    0x258bb74: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x258bb79: mov    rax,QWORD PTR [rip+0x1587998]        # 3b13518 <vtable for GameEffects::Effects::AdjustPlayerEraScorePerNonBarbarianUnitSeaKilled+0xc0a60>
    0x258bb80: add    rax,0x10
    0x258bb84: mov    QWORD PTR [rbx],rax
    0x258bb87: pop    rbx
    0x258bb88: ret
    */
    xp2::unimplemented(0x258bb70);
}

} // namespace xp2::GameEffects::Effects
