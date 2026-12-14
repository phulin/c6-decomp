#include "xp2/GameEffects/Effects/AdjustPlayerEraScorePerSpySuccessfulMission.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23a7120
const char * AdjustPlayerEraScorePerSpySuccessfulMission::GetTypeName() {
    /* XP2 assembly
    0x23a7120: lea    rax,[rip+0xaf77be]        # 2e9e8e5 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x91b5>
    0x23a7127: ret
    */
    xp2::unimplemented(0x23a7120);
}

// XP2 pending 0x23a7130
void AdjustPlayerEraScorePerSpySuccessfulMission::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a7130: ret
    */
    xp2::unimplemented(0x23a7130);
}

// XP2 pending 0x24361f0
AdjustPlayerEraScorePerSpySuccessfulMission::~AdjustPlayerEraScorePerSpySuccessfulMission() {
    /* XP2 assembly
    0x24361f0: push   rbx
    0x24361f1: mov    rbx,rdi
    0x24361f4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24361f9: mov    rdi,rbx
    0x24361fc: pop    rbx
    0x24361fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24361f0);
}

// XP2 pending 0x258c630
AdjustPlayerEraScorePerSpySuccessfulMission::AdjustPlayerEraScorePerSpySuccessfulMission() {
    /* XP2 assembly
    0x258c630: push   rbx
    0x258c631: mov    rbx,rdi
    0x258c634: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x258c639: mov    rax,QWORD PTR [rip+0x157c6e0]        # 3b08d20 <vtable for GameEffects::Effects::AdjustPlayerEraScorePerSpySuccessfulMission+0xb6128>
    0x258c640: add    rax,0x10
    0x258c644: mov    QWORD PTR [rbx],rax
    0x258c647: pop    rbx
    0x258c648: ret
    */
    xp2::unimplemented(0x258c630);
}

} // namespace xp2::GameEffects::Effects
