#include "xp2/GameEffects/Effects/GrantCityYieldBuildingCreated.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2369de0
const char * GrantCityYieldBuildingCreated::GetTypeName() {
    /* XP2 assembly
    0x2369de0: lea    rax,[rip+0xb31042]        # 2e9ae29 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x56f9>
    0x2369de7: ret
    */
    xp2::unimplemented(0x2369de0);
}

// XP2 pending 0x2369df0
void GrantCityYieldBuildingCreated::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2369df0: ret
    */
    xp2::unimplemented(0x2369df0);
}

// XP2 pending 0x24343f0
GrantCityYieldBuildingCreated::~GrantCityYieldBuildingCreated() {
    /* XP2 assembly
    0x24343f0: push   rbx
    0x24343f1: mov    rbx,rdi
    0x24343f4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24343f9: mov    rdi,rbx
    0x24343fc: pop    rbx
    0x24343fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24343f0);
}

// XP2 pending 0x24e39a0
GrantCityYieldBuildingCreated::GrantCityYieldBuildingCreated() {
    /* XP2 assembly
    0x24e39a0: push   rbx
    0x24e39a1: mov    rbx,rdi
    0x24e39a4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24e39a9: mov    rax,QWORD PTR [rip+0x162d748]        # 3b110f8 <vtable for GameEffects::Effects::GrantCityYieldBuildingCreated+0xc9240>
    0x24e39b0: add    rax,0x10
    0x24e39b4: mov    QWORD PTR [rbx],rax
    0x24e39b7: pop    rbx
    0x24e39b8: ret
    */
    xp2::unimplemented(0x24e39a0);
}

} // namespace xp2::GameEffects::Effects
