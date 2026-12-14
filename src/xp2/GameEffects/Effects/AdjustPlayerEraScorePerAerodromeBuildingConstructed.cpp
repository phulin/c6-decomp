#include "xp2/GameEffects/Effects/AdjustPlayerEraScorePerAerodromeBuildingConstructed.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23a5e20
const char * AdjustPlayerEraScorePerAerodromeBuildingConstructed::GetTypeName() {
    /* XP2 assembly
    0x23a5e20: lea    rax,[rip+0xaf8762]        # 2e9e589 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8e59>
    0x23a5e27: ret
    */
    xp2::unimplemented(0x23a5e20);
}

// XP2 pending 0x23a5e30
void AdjustPlayerEraScorePerAerodromeBuildingConstructed::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a5e30: ret
    */
    xp2::unimplemented(0x23a5e30);
}

// XP2 pending 0x2435ff0
AdjustPlayerEraScorePerAerodromeBuildingConstructed::~AdjustPlayerEraScorePerAerodromeBuildingConstructed() {
    /* XP2 assembly
    0x2435ff0: push   rbx
    0x2435ff1: mov    rbx,rdi
    0x2435ff4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2435ff9: mov    rdi,rbx
    0x2435ffc: pop    rbx
    0x2435ffd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2435ff0);
}

// XP2 pending 0x2587030
AdjustPlayerEraScorePerAerodromeBuildingConstructed::AdjustPlayerEraScorePerAerodromeBuildingConstructed() {
    /* XP2 assembly
    0x2587030: push   rbx
    0x2587031: mov    rbx,rdi
    0x2587034: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2587039: mov    rax,QWORD PTR [rip+0x15947c8]        # 3b1b808 <vtable for GameEffects::Effects::AdjustPlayerEraScorePerAerodromeBuildingConstructed+0xc9610>
    0x2587040: add    rax,0x10
    0x2587044: mov    QWORD PTR [rbx],rax
    0x2587047: pop    rbx
    0x2587048: ret
    */
    xp2::unimplemented(0x2587030);
}

} // namespace xp2::GameEffects::Effects
