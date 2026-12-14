#include "xp2/GameEffects/Effects/AdjustPlayerEraScorePerCurrentTech.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23a68d0
const char * AdjustPlayerEraScorePerCurrentTech::GetTypeName() {
    /* XP2 assembly
    0x23a68d0: lea    rax,[rip+0xaf7e6e]        # 2e9e745 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9015>
    0x23a68d7: ret
    */
    xp2::unimplemented(0x23a68d0);
}

// XP2 pending 0x23a68e0
void AdjustPlayerEraScorePerCurrentTech::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a68e0: ret
    */
    xp2::unimplemented(0x23a68e0);
}

// XP2 pending 0x2436110
AdjustPlayerEraScorePerCurrentTech::~AdjustPlayerEraScorePerCurrentTech() {
    /* XP2 assembly
    0x2436110: push   rbx
    0x2436111: mov    rbx,rdi
    0x2436114: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2436119: mov    rdi,rbx
    0x243611c: pop    rbx
    0x243611d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2436110);
}

// XP2 pending 0x258a090
AdjustPlayerEraScorePerCurrentTech::AdjustPlayerEraScorePerCurrentTech() {
    /* XP2 assembly
    0x258a090: push   rbx
    0x258a091: mov    rbx,rdi
    0x258a094: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x258a099: mov    rax,QWORD PTR [rip+0x1592428]        # 3b1c4c8 <vtable for GameEffects::Effects::AdjustPlayerEraScorePerCurrentTech+0xc9d30>
    0x258a0a0: add    rax,0x10
    0x258a0a4: mov    QWORD PTR [rbx],rax
    0x258a0a7: pop    rbx
    0x258a0a8: ret
    */
    xp2::unimplemented(0x258a090);
}

} // namespace xp2::GameEffects::Effects
