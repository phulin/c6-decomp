#include "xp2/GameEffects/Effects/AdjustBuildingSpreadCharges.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23455b0
const char * AdjustBuildingSpreadCharges::GetTypeName() {
    /* XP2 assembly
    0x23455b0: lea    rax,[rip+0xb51ca3]        # 2e9725a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1b2a>
    0x23455b7: ret
    */
    xp2::unimplemented(0x23455b0);
}

// XP2 pending 0x23455c0
void AdjustBuildingSpreadCharges::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23455c0: ret
    */
    xp2::unimplemented(0x23455c0);
}

// XP2 pending 0x24310c0
AdjustBuildingSpreadCharges::~AdjustBuildingSpreadCharges() {
    /* XP2 assembly
    0x24310c0: push   rbx
    0x24310c1: mov    rbx,rdi
    0x24310c4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24310c9: mov    rdi,rbx
    0x24310cc: pop    rbx
    0x24310cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24310c0);
}

// XP2 pending 0x246f180
AdjustBuildingSpreadCharges::AdjustBuildingSpreadCharges() {
    /* XP2 assembly
    0x246f180: push   rbx
    0x246f181: mov    rbx,rdi
    0x246f184: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x246f189: mov    rax,QWORD PTR [rip+0x1699050]        # 3b081e0 <vtable for GameEffects::Effects::AdjustBuildingSpreadCharges+0xcdce8>
    0x246f190: add    rax,0x10
    0x246f194: mov    QWORD PTR [rbx],rax
    0x246f197: pop    rbx
    0x246f198: ret
    */
    xp2::unimplemented(0x246f180);
}

} // namespace xp2::GameEffects::Effects
