#include "xp2/GameEffects/Effects/AdjustCityPopulationCreateUnit.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23cf0e0
const char * AdjustCityPopulationCreateUnit::GetTypeName() {
    /* XP2 assembly
    0x23cf0e0: lea    rax,[rip+0xad3237]        # 2ea231e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xcbee>
    0x23cf0e7: ret
    */
    xp2::unimplemented(0x23cf0e0);
}

// XP2 pending 0x23cf0f0
void AdjustCityPopulationCreateUnit::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23cf0f0: ret
    */
    xp2::unimplemented(0x23cf0f0);
}

// XP2 pending 0x24376d0
AdjustCityPopulationCreateUnit::~AdjustCityPopulationCreateUnit() {
    /* XP2 assembly
    0x24376d0: push   rbx
    0x24376d1: mov    rbx,rdi
    0x24376d4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24376d9: mov    rdi,rbx
    0x24376dc: pop    rbx
    0x24376dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24376d0);
}

// XP2 pending 0x25ec520
AdjustCityPopulationCreateUnit::AdjustCityPopulationCreateUnit() {
    /* XP2 assembly
    0x25ec520: push   rbx
    0x25ec521: mov    rbx,rdi
    0x25ec524: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x25ec529: mov    rax,QWORD PTR [rip+0x1529238]        # 3b15768 <vtable for GameEffects::Effects::AdjustCityPopulationCreateUnit+0xbc930>
    0x25ec530: add    rax,0x10
    0x25ec534: mov    QWORD PTR [rbx],rax
    0x25ec537: pop    rbx
    0x25ec538: ret
    */
    xp2::unimplemented(0x25ec520);
}

} // namespace xp2::GameEffects::Effects
