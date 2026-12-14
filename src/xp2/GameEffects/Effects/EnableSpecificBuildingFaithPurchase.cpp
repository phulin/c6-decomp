#include "xp2/GameEffects/Effects/EnableSpecificBuildingFaithPurchase.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23695d0
const char * EnableSpecificBuildingFaithPurchase::GetTypeName() {
    /* XP2 assembly
    0x23695d0: lea    rax,[rip+0xb317cb]        # 2e9ada2 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5672>
    0x23695d7: ret
    */
    xp2::unimplemented(0x23695d0);
}

// XP2 pending 0x23695e0
void EnableSpecificBuildingFaithPurchase::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23695e0: ret
    */
    xp2::unimplemented(0x23695e0);
}

// XP2 pending 0x2434290
EnableSpecificBuildingFaithPurchase::~EnableSpecificBuildingFaithPurchase() {
    /* XP2 assembly
    0x2434290: push   rbx
    0x2434291: mov    rbx,rdi
    0x2434294: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2434299: mov    rdi,rbx
    0x243429c: pop    rbx
    0x243429d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2434290);
}

// XP2 pending 0x24e0990
EnableSpecificBuildingFaithPurchase::EnableSpecificBuildingFaithPurchase() {
    /* XP2 assembly
    0x24e0990: push   rbx
    0x24e0991: mov    rbx,rdi
    0x24e0994: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24e0999: mov    rax,QWORD PTR [rip+0x1635f88]        # 3b16928 <vtable for GameEffects::Effects::EnableSpecificBuildingFaithPurchase+0xcf0a0>
    0x24e09a0: add    rax,0x10
    0x24e09a4: mov    QWORD PTR [rbx],rax
    0x24e09a7: pop    rbx
    0x24e09a8: ret
    */
    xp2::unimplemented(0x24e0990);
}

} // namespace xp2::GameEffects::Effects
