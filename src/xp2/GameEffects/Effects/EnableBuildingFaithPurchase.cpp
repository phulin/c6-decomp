#include "xp2/GameEffects/Effects/EnableBuildingFaithPurchase.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23694f0
const char * EnableBuildingFaithPurchase::GetTypeName() {
    /* XP2 assembly
    0x23694f0: lea    rax,[rip+0xb31885]        # 2e9ad7c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x564c>
    0x23694f7: ret
    */
    xp2::unimplemented(0x23694f0);
}

// XP2 pending 0x2369500
void EnableBuildingFaithPurchase::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2369500: ret
    */
    xp2::unimplemented(0x2369500);
}

// XP2 pending 0x2434270
EnableBuildingFaithPurchase::~EnableBuildingFaithPurchase() {
    /* XP2 assembly
    0x2434270: push   rbx
    0x2434271: mov    rbx,rdi
    0x2434274: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2434279: mov    rdi,rbx
    0x243427c: pop    rbx
    0x243427d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2434270);
}

// XP2 pending 0x24e0430
EnableBuildingFaithPurchase::EnableBuildingFaithPurchase() {
    /* XP2 assembly
    0x24e0430: push   rbx
    0x24e0431: mov    rbx,rdi
    0x24e0434: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24e0439: mov    rax,QWORD PTR [rip+0x1630588]        # 3b109c8 <vtable for GameEffects::Effects::EnableBuildingFaithPurchase+0xc91e8>
    0x24e0440: add    rax,0x10
    0x24e0444: mov    QWORD PTR [rbx],rax
    0x24e0447: pop    rbx
    0x24e0448: ret
    */
    xp2::unimplemented(0x24e0430);
}

} // namespace xp2::GameEffects::Effects
