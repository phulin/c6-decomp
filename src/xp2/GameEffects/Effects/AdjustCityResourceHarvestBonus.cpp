#include "xp2/GameEffects/Effects/AdjustCityResourceHarvestBonus.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23a39a0
const char * AdjustCityResourceHarvestBonus::GetTypeName() {
    /* XP2 assembly
    0x23a39a0: lea    rax,[rip+0xafa643]        # 2e9dfea <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x88ba>
    0x23a39a7: ret
    */
    xp2::unimplemented(0x23a39a0);
}

// XP2 pending 0x23a39b0
void AdjustCityResourceHarvestBonus::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a39b0: ret
    */
    xp2::unimplemented(0x23a39b0);
}

// XP2 pending 0x2435c30
AdjustCityResourceHarvestBonus::~AdjustCityResourceHarvestBonus() {
    /* XP2 assembly
    0x2435c30: push   rbx
    0x2435c31: mov    rbx,rdi
    0x2435c34: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2435c39: mov    rdi,rbx
    0x2435c3c: pop    rbx
    0x2435c3d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2435c30);
}

// XP2 pending 0x257ddb0
AdjustCityResourceHarvestBonus::AdjustCityResourceHarvestBonus() {
    /* XP2 assembly
    0x257ddb0: push   rbx
    0x257ddb1: mov    rbx,rdi
    0x257ddb4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x257ddb9: mov    rax,QWORD PTR [rip+0x159ff28]        # 3b1dce8 <vtable for GameEffects::Effects::AdjustCityResourceHarvestBonus+0xccbd0>
    0x257ddc0: add    rax,0x10
    0x257ddc4: mov    QWORD PTR [rbx],rax
    0x257ddc7: pop    rbx
    0x257ddc8: ret
    */
    xp2::unimplemented(0x257ddb0);
}

} // namespace xp2::GameEffects::Effects
