#include "xp2/GameEffects/Effects/AdjustCityYieldPerTerrainClassCities.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23cf810
const char * AdjustCityYieldPerTerrainClassCities::GetTypeName() {
    /* XP2 assembly
    0x23cf810: lea    rax,[rip+0xad2d1b]        # 2ea2532 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xce02>
    0x23cf817: ret
    */
    xp2::unimplemented(0x23cf810);
}

// XP2 pending 0x23cf820
void AdjustCityYieldPerTerrainClassCities::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23cf820: ret
    */
    xp2::unimplemented(0x23cf820);
}

// XP2 pending 0x24377d0
AdjustCityYieldPerTerrainClassCities::~AdjustCityYieldPerTerrainClassCities() {
    /* XP2 assembly
    0x24377d0: push   rbx
    0x24377d1: mov    rbx,rdi
    0x24377d4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24377d9: mov    rdi,rbx
    0x24377dc: pop    rbx
    0x24377dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24377d0);
}

// XP2 pending 0x25eefe0
AdjustCityYieldPerTerrainClassCities::AdjustCityYieldPerTerrainClassCities() {
    /* XP2 assembly
    0x25eefe0: push   rbx
    0x25eefe1: mov    rbx,rdi
    0x25eefe4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x25eefe9: mov    rax,QWORD PTR [rip+0x1527220]        # 3b16210 <vtable for GameEffects::Effects::AdjustCityYieldPerTerrainClassCities+0xbced8>
    0x25eeff0: add    rax,0x10
    0x25eeff4: mov    QWORD PTR [rbx],rax
    0x25eeff7: pop    rbx
    0x25eeff8: ret
    */
    xp2::unimplemented(0x25eefe0);
}

} // namespace xp2::GameEffects::Effects
