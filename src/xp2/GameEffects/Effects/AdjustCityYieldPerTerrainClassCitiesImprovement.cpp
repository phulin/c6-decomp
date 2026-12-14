#include "xp2/GameEffects/Effects/AdjustCityYieldPerTerrainClassCitiesImprovement.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23cf930
const char * AdjustCityYieldPerTerrainClassCitiesImprovement::GetTypeName() {
    /* XP2 assembly
    0x23cf930: lea    rax,[rip+0xa4298a]        # 2e122c1 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x811>
    0x23cf937: ret
    */
    xp2::unimplemented(0x23cf930);
}

// XP2 pending 0x23cf940
void AdjustCityYieldPerTerrainClassCitiesImprovement::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23cf940: ret
    */
    xp2::unimplemented(0x23cf940);
}

// XP2 pending 0x24377f0
AdjustCityYieldPerTerrainClassCitiesImprovement::~AdjustCityYieldPerTerrainClassCitiesImprovement() {
    /* XP2 assembly
    0x24377f0: push   rbx
    0x24377f1: mov    rbx,rdi
    0x24377f4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24377f9: mov    rdi,rbx
    0x24377fc: pop    rbx
    0x24377fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24377f0);
}

// XP2 pending 0x25ef540
AdjustCityYieldPerTerrainClassCitiesImprovement::AdjustCityYieldPerTerrainClassCitiesImprovement() {
    /* XP2 assembly
    0x25ef540: push   rbx
    0x25ef541: mov    rbx,rdi
    0x25ef544: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x25ef549: mov    rax,QWORD PTR [rip+0x151be00]        # 3b0b350 <vtable for GameEffects::Effects::AdjustCityYieldPerTerrainClassCitiesImprovement+0xb1f78>
    0x25ef550: add    rax,0x10
    0x25ef554: mov    QWORD PTR [rbx],rax
    0x25ef557: pop    rbx
    0x25ef558: ret
    */
    xp2::unimplemented(0x25ef540);
}

} // namespace xp2::GameEffects::Effects
