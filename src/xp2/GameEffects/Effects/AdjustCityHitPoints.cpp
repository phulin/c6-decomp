#include "xp2/GameEffects/Effects/AdjustCityHitPoints.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23437e0
const char * AdjustCityHitPoints::GetTypeName() {
    /* XP2 assembly
    0x23437e0: lea    rax,[rip+0xb53812]        # 2e96ff9 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x18c9>
    0x23437e7: ret
    */
    xp2::unimplemented(0x23437e0);
}

// XP2 pending 0x23437f0
void AdjustCityHitPoints::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23437f0: ret
    */
    xp2::unimplemented(0x23437f0);
}

// XP2 pending 0x2430e10
AdjustCityHitPoints::~AdjustCityHitPoints() {
    /* XP2 assembly
    0x2430e10: push   rbx
    0x2430e11: mov    rbx,rdi
    0x2430e14: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2430e19: mov    rdi,rbx
    0x2430e1c: pop    rbx
    0x2430e1d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2430e10);
}

// XP2 pending 0x24684f0
AdjustCityHitPoints::AdjustCityHitPoints() {
    /* XP2 assembly
    0x24684f0: push   rbx
    0x24684f1: mov    rbx,rdi
    0x24684f4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24684f9: mov    rax,QWORD PTR [rip+0x16b86f8]        # 3b20bf8 <vtable for GameEffects::Effects::AdjustCityHitPoints+0xe73e0>
    0x2468500: add    rax,0x10
    0x2468504: mov    QWORD PTR [rbx],rax
    0x2468507: pop    rbx
    0x2468508: ret
    */
    xp2::unimplemented(0x24684f0);
}

} // namespace xp2::GameEffects::Effects
