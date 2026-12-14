#include "xp2/GameEffects/Effects/AdjustPlayerEraScorePerArmyKilled.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23a5f50
const char * AdjustPlayerEraScorePerArmyKilled::GetTypeName() {
    /* XP2 assembly
    0x23a5f50: lea    rax,[rip+0xaf8674]        # 2e9e5cb <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8e9b>
    0x23a5f57: ret
    */
    xp2::unimplemented(0x23a5f50);
}

// XP2 pending 0x23a5f60
void AdjustPlayerEraScorePerArmyKilled::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a5f60: ret
    */
    xp2::unimplemented(0x23a5f60);
}

// XP2 pending 0x2436010
AdjustPlayerEraScorePerArmyKilled::~AdjustPlayerEraScorePerArmyKilled() {
    /* XP2 assembly
    0x2436010: push   rbx
    0x2436011: mov    rbx,rdi
    0x2436014: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2436019: mov    rdi,rbx
    0x243601c: pop    rbx
    0x243601d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2436010);
}

// XP2 pending 0x2587590
AdjustPlayerEraScorePerArmyKilled::AdjustPlayerEraScorePerArmyKilled() {
    /* XP2 assembly
    0x2587590: push   rbx
    0x2587591: mov    rbx,rdi
    0x2587594: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2587599: mov    rax,QWORD PTR [rip+0x158fe38]        # 3b173d8 <vtable for GameEffects::Effects::AdjustPlayerEraScorePerArmyKilled+0xc5140>
    0x25875a0: add    rax,0x10
    0x25875a4: mov    QWORD PTR [rbx],rax
    0x25875a7: pop    rbx
    0x25875a8: ret
    */
    xp2::unimplemented(0x2587590);
}

} // namespace xp2::GameEffects::Effects
