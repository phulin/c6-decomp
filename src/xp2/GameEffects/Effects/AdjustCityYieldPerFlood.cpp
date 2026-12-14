#include "xp2/GameEffects/Effects/AdjustCityYieldPerFlood.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23cf6f0
const char * AdjustCityYieldPerFlood::GetTypeName() {
    /* XP2 assembly
    0x23cf6f0: lea    rax,[rip+0xad2e18]        # 2ea250f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xcddf>
    0x23cf6f7: ret
    */
    xp2::unimplemented(0x23cf6f0);
}

// XP2 pending 0x23cf700
void AdjustCityYieldPerFlood::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23cf700: ret
    */
    xp2::unimplemented(0x23cf700);
}

// XP2 pending 0x24377b0
AdjustCityYieldPerFlood::~AdjustCityYieldPerFlood() {
    /* XP2 assembly
    0x24377b0: push   rbx
    0x24377b1: mov    rbx,rdi
    0x24377b4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24377b9: mov    rdi,rbx
    0x24377bc: pop    rbx
    0x24377bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24377b0);
}

// XP2 pending 0x25eea80
AdjustCityYieldPerFlood::AdjustCityYieldPerFlood() {
    /* XP2 assembly
    0x25eea80: push   rbx
    0x25eea81: mov    rbx,rdi
    0x25eea84: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x25eea89: mov    rax,QWORD PTR [rip+0x15254f8]        # 3b13f88 <vtable for GameEffects::Effects::AdjustCityYieldPerFlood+0xbacf0>
    0x25eea90: add    rax,0x10
    0x25eea94: mov    QWORD PTR [rbx],rax
    0x25eea97: pop    rbx
    0x25eea98: ret
    */
    xp2::unimplemented(0x25eea80);
}

} // namespace xp2::GameEffects::Effects
