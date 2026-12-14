#include "xp2/GameEffects/Effects/AdjustCityExtraAccumulateSpecificResource.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23ce8b0
const char * AdjustCityExtraAccumulateSpecificResource::GetTypeName() {
    /* XP2 assembly
    0x23ce8b0: lea    rax,[rip+0xad39b5]        # 2ea226c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xcb3c>
    0x23ce8b7: ret
    */
    xp2::unimplemented(0x23ce8b0);
}

// XP2 pending 0x23ce8c0
void AdjustCityExtraAccumulateSpecificResource::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23ce8c0: ret
    */
    xp2::unimplemented(0x23ce8c0);
}

// XP2 pending 0x24375f0
AdjustCityExtraAccumulateSpecificResource::~AdjustCityExtraAccumulateSpecificResource() {
    /* XP2 assembly
    0x24375f0: push   rbx
    0x24375f1: mov    rbx,rdi
    0x24375f4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24375f9: mov    rdi,rbx
    0x24375fc: pop    rbx
    0x24375fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24375f0);
}

// XP2 pending 0x25e9f80
AdjustCityExtraAccumulateSpecificResource::AdjustCityExtraAccumulateSpecificResource() {
    /* XP2 assembly
    0x25e9f80: push   rbx
    0x25e9f81: mov    rbx,rdi
    0x25e9f84: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x25e9f89: mov    rax,QWORD PTR [rip+0x151f910]        # 3b098a0 <vtable for GameEffects::Effects::AdjustCityExtraAccumulateSpecificResource+0xb0eb8>
    0x25e9f90: add    rax,0x10
    0x25e9f94: mov    QWORD PTR [rbx],rax
    0x25e9f97: pop    rbx
    0x25e9f98: ret
    */
    xp2::unimplemented(0x25e9f80);
}

} // namespace xp2::GameEffects::Effects
