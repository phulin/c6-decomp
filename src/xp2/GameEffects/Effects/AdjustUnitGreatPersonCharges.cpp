#include "xp2/GameEffects/Effects/AdjustUnitGreatPersonCharges.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2357f80
const char * AdjustUnitGreatPersonCharges::GetTypeName() {
    /* XP2 assembly
    0x2357f80: lea    rax,[rip+0xb40f88]        # 2e98f0f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x37df>
    0x2357f87: ret
    */
    xp2::unimplemented(0x2357f80);
}

// XP2 pending 0x2357f90
void AdjustUnitGreatPersonCharges::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2357f90: ret
    */
    xp2::unimplemented(0x2357f90);
}

// XP2 pending 0x24330c0
AdjustUnitGreatPersonCharges::~AdjustUnitGreatPersonCharges() {
    /* XP2 assembly
    0x24330c0: push   rbx
    0x24330c1: mov    rbx,rdi
    0x24330c4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24330c9: mov    rdi,rbx
    0x24330cc: pop    rbx
    0x24330cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24330c0);
}

// XP2 pending 0x24bbd70
AdjustUnitGreatPersonCharges::AdjustUnitGreatPersonCharges() {
    /* XP2 assembly
    0x24bbd70: push   rbx
    0x24bbd71: mov    rbx,rdi
    0x24bbd74: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24bbd79: mov    rax,QWORD PTR [rip+0x1650508]        # 3b0c288 <vtable for GameEffects::Effects::AdjustUnitGreatPersonCharges+0xc9110>
    0x24bbd80: add    rax,0x10
    0x24bbd84: mov    QWORD PTR [rbx],rax
    0x24bbd87: pop    rbx
    0x24bbd88: ret
    */
    xp2::unimplemented(0x24bbd70);
}

} // namespace xp2::GameEffects::Effects
