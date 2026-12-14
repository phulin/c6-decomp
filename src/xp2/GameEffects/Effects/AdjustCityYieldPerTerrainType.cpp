#include "xp2/GameEffects/Effects/AdjustCityYieldPerTerrainType.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2349840
const char * AdjustCityYieldPerTerrainType::GetTypeName() {
    /* XP2 assembly
    0x2349840: lea    rax,[rip+0xb4dfab]        # 2e977f2 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x20c2>
    0x2349847: ret
    */
    xp2::unimplemented(0x2349840);
}

// XP2 pending 0x2349850
void AdjustCityYieldPerTerrainType::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2349850: ret
    */
    xp2::unimplemented(0x2349850);
}

// XP2 pending 0x2431760
AdjustCityYieldPerTerrainType::~AdjustCityYieldPerTerrainType() {
    /* XP2 assembly
    0x2431760: push   rbx
    0x2431761: mov    rbx,rdi
    0x2431764: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431769: mov    rdi,rbx
    0x243176c: pop    rbx
    0x243176d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2431760);
}

// XP2 pending 0x247f2d0
AdjustCityYieldPerTerrainType::AdjustCityYieldPerTerrainType() {
    /* XP2 assembly
    0x247f2d0: push   rbx
    0x247f2d1: mov    rbx,rdi
    0x247f2d4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x247f2d9: mov    rax,QWORD PTR [rip+0x169f778]        # 3b1ea58 <vtable for GameEffects::Effects::AdjustCityYieldPerTerrainType+0xe27e0>
    0x247f2e0: add    rax,0x10
    0x247f2e4: mov    QWORD PTR [rbx],rax
    0x247f2e7: add    rbx,0x10
    0x247f2eb: mov    rdi,rbx
    0x247f2ee: pop    rbx
    0x247f2ef: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    xp2::unimplemented(0x247f2d0);
}

} // namespace xp2::GameEffects::Effects
