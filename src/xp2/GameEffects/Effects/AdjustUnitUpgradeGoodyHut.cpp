#include "xp2/GameEffects/Effects/AdjustUnitUpgradeGoodyHut.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x235be20
const char * AdjustUnitUpgradeGoodyHut::GetTypeName() {
    /* XP2 assembly
    0x235be20: lea    rax,[rip+0xb3d68e]        # 2e994b5 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3d85>
    0x235be27: ret
    */
    xp2::unimplemented(0x235be20);
}

// XP2 pending 0x235be30
void AdjustUnitUpgradeGoodyHut::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x235be30: ret
    */
    xp2::unimplemented(0x235be30);
}

// XP2 pending 0x24337e0
AdjustUnitUpgradeGoodyHut::~AdjustUnitUpgradeGoodyHut() {
    /* XP2 assembly
    0x24337e0: push   rbx
    0x24337e1: mov    rbx,rdi
    0x24337e4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24337e9: mov    rdi,rbx
    0x24337ec: pop    rbx
    0x24337ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24337e0);
}

// XP2 pending 0x24cb0c0
AdjustUnitUpgradeGoodyHut::AdjustUnitUpgradeGoodyHut() {
    /* XP2 assembly
    0x24cb0c0: push   rbx
    0x24cb0c1: mov    rbx,rdi
    0x24cb0c4: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24cb0c9: mov    rax,QWORD PTR [rip+0x1647888]        # 3b12958 <vtable for GameEffects::Effects::AdjustUnitUpgradeGoodyHut+0xcdbd0>
    0x24cb0d0: add    rax,0x10
    0x24cb0d4: mov    QWORD PTR [rbx],rax
    0x24cb0d7: pop    rbx
    0x24cb0d8: ret
    */
    xp2::unimplemented(0x24cb0c0);
}

} // namespace xp2::GameEffects::Effects
