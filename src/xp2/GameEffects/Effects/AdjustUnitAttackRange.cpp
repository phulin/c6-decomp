#include "xp2/GameEffects/Effects/AdjustUnitAttackRange.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23554d0
const char * AdjustUnitAttackRange::GetTypeName() {
    /* XP2 assembly
    0x23554d0: lea    rax,[rip+0xb435a2]        # 2e98a79 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3349>
    0x23554d7: ret
    */
    xp2::unimplemented(0x23554d0);
}

// XP2 pending 0x23554e0
void AdjustUnitAttackRange::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23554e0: ret
    */
    xp2::unimplemented(0x23554e0);
}

// XP2 pending 0x2432bd0
AdjustUnitAttackRange::~AdjustUnitAttackRange() {
    /* XP2 assembly
    0x2432bd0: push   rbx
    0x2432bd1: mov    rbx,rdi
    0x2432bd4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432bd9: mov    rdi,rbx
    0x2432bdc: pop    rbx
    0x2432bdd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2432bd0);
}

// XP2 pending 0x24b1140
AdjustUnitAttackRange::AdjustUnitAttackRange() {
    /* XP2 assembly
    0x24b1140: push   rbx
    0x24b1141: mov    rbx,rdi
    0x24b1144: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24b1149: mov    rax,QWORD PTR [rip+0x1659e78]        # 3b0afc8 <vtable for GameEffects::Effects::AdjustUnitAttackRange+0xc9250>
    0x24b1150: add    rax,0x10
    0x24b1154: mov    QWORD PTR [rbx],rax
    0x24b1157: pop    rbx
    0x24b1158: ret
    */
    xp2::unimplemented(0x24b1140);
}

} // namespace xp2::GameEffects::Effects
