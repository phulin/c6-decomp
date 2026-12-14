#include "xp2/GameEffects/Effects/AdjustPlayerEraScorePerCityReligionConversion.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23a61b0
const char * AdjustPlayerEraScorePerCityReligionConversion::GetTypeName() {
    /* XP2 assembly
    0x23a61b0: lea    rax,[rip+0xaf8479]        # 2e9e630 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8f00>
    0x23a61b7: ret
    */
    xp2::unimplemented(0x23a61b0);
}

// XP2 pending 0x23a61c0
void AdjustPlayerEraScorePerCityReligionConversion::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a61c0: ret
    */
    xp2::unimplemented(0x23a61c0);
}

// XP2 pending 0x2436050
AdjustPlayerEraScorePerCityReligionConversion::~AdjustPlayerEraScorePerCityReligionConversion() {
    /* XP2 assembly
    0x2436050: push   rbx
    0x2436051: mov    rbx,rdi
    0x2436054: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2436059: mov    rdi,rbx
    0x243605c: pop    rbx
    0x243605d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2436050);
}

// XP2 pending 0x2588050
AdjustPlayerEraScorePerCityReligionConversion::AdjustPlayerEraScorePerCityReligionConversion() {
    /* XP2 assembly
    0x2588050: push   rbx
    0x2588051: mov    rbx,rdi
    0x2588054: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2588059: mov    rax,QWORD PTR [rip+0x1594748]        # 3b1c7a8 <vtable for GameEffects::Effects::AdjustPlayerEraScorePerCityReligionConversion+0xca3d0>
    0x2588060: add    rax,0x10
    0x2588064: mov    QWORD PTR [rbx],rax
    0x2588067: pop    rbx
    0x2588068: ret
    */
    xp2::unimplemented(0x2588050);
}

} // namespace xp2::GameEffects::Effects
