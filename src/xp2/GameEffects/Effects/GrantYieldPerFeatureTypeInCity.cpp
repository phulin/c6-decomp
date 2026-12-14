#include "xp2/GameEffects/Effects/GrantYieldPerFeatureTypeInCity.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x236f080
const char * GrantYieldPerFeatureTypeInCity::GetTypeName() {
    /* XP2 assembly
    0x236f080: lea    rax,[rip+0xb2c3a6]        # 2e9b42d <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5cfd>
    0x236f087: ret
    */
    xp2::unimplemented(0x236f080);
}

// XP2 pending 0x236f090
void GrantYieldPerFeatureTypeInCity::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x236f090: ret
    */
    xp2::unimplemented(0x236f090);
}

// XP2 pending 0x2434a90
GrantYieldPerFeatureTypeInCity::~GrantYieldPerFeatureTypeInCity() {
    /* XP2 assembly
    0x2434a90: push   rbx
    0x2434a91: mov    rbx,rdi
    0x2434a94: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2434a99: mov    rdi,rbx
    0x2434a9c: pop    rbx
    0x2434a9d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2434a90);
}

// XP2 pending 0x24f35c0
GrantYieldPerFeatureTypeInCity::GrantYieldPerFeatureTypeInCity() {
    /* XP2 assembly
    0x24f35c0: push   rbx
    0x24f35c1: mov    rbx,rdi
    0x24f35c4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24f35c9: mov    rax,QWORD PTR [rip+0x161fc20]        # 3b131f0 <vtable for GameEffects::Effects::GrantYieldPerFeatureTypeInCity+0xc96e8>
    0x24f35d0: add    rax,0x10
    0x24f35d4: mov    QWORD PTR [rbx],rax
    0x24f35d7: pop    rbx
    0x24f35d8: ret
    */
    xp2::unimplemented(0x24f35c0);
}

} // namespace xp2::GameEffects::Effects
