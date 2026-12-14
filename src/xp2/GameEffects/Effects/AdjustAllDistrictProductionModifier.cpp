#include "xp2/GameEffects/Effects/AdjustAllDistrictProductionModifier.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2344910
const char * AdjustAllDistrictProductionModifier::GetTypeName() {
    /* XP2 assembly
    0x2344910: lea    rax,[rip+0xb528bc]        # 2e971d3 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1aa3>
    0x2344917: ret
    */
    xp2::unimplemented(0x2344910);
}

// XP2 pending 0x2344920
void AdjustAllDistrictProductionModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2344920: ret
    */
    xp2::unimplemented(0x2344920);
}

// XP2 pending 0x2430fb0
AdjustAllDistrictProductionModifier::~AdjustAllDistrictProductionModifier() {
    /* XP2 assembly
    0x2430fb0: push   rbx
    0x2430fb1: mov    rbx,rdi
    0x2430fb4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2430fb9: mov    rdi,rbx
    0x2430fbc: pop    rbx
    0x2430fbd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2430fb0);
}

// XP2 pending 0x246cb10
AdjustAllDistrictProductionModifier::AdjustAllDistrictProductionModifier() {
    /* XP2 assembly
    0x246cb10: push   rbx
    0x246cb11: mov    rbx,rdi
    0x246cb14: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x246cb19: mov    rax,QWORD PTR [rip+0x16af768]        # 3b1c288 <vtable for GameEffects::Effects::AdjustAllDistrictProductionModifier+0xe21f0>
    0x246cb20: add    rax,0x10
    0x246cb24: mov    QWORD PTR [rbx],rax
    0x246cb27: pop    rbx
    0x246cb28: ret
    */
    xp2::unimplemented(0x246cb10);
}

} // namespace xp2::GameEffects::Effects
