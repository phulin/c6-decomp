#include "xp2/GameEffects/Effects/AdjustReligionAmenitiesForMinimumFollowers.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23d64f0
const char * AdjustReligionAmenitiesForMinimumFollowers::GetTypeName() {
    /* XP2 assembly
    0x23d64f0: lea    rax,[rip+0xacd3a8]        # 2ea389f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe16f>
    0x23d64f7: ret
    */
    xp2::unimplemented(0x23d64f0);
}

// XP2 pending 0x23d6500
void AdjustReligionAmenitiesForMinimumFollowers::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d6500: ret
    */
    xp2::unimplemented(0x23d6500);
}

// XP2 pending 0x2438240
AdjustReligionAmenitiesForMinimumFollowers::~AdjustReligionAmenitiesForMinimumFollowers() {
    /* XP2 assembly
    0x2438240: push   rbx
    0x2438241: mov    rbx,rdi
    0x2438244: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2438249: mov    rdi,rbx
    0x243824c: pop    rbx
    0x243824d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2438240);
}

// XP2 pending 0x260a780
AdjustReligionAmenitiesForMinimumFollowers::AdjustReligionAmenitiesForMinimumFollowers() {
    /* XP2 assembly
    0x260a780: push   rbx
    0x260a781: mov    rbx,rdi
    0x260a784: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x260a789: mov    rax,QWORD PTR [rip+0x150ddb0]        # 3b18540 <vtable for GameEffects::Effects::AdjustReligionAmenitiesForMinimumFollowers+0xbbf58>
    0x260a790: add    rax,0x10
    0x260a794: mov    QWORD PTR [rbx],rax
    0x260a797: pop    rbx
    0x260a798: ret
    */
    xp2::unimplemented(0x260a780);
}

} // namespace xp2::GameEffects::Effects
