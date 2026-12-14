#include "xp2/GameEffects/Effects/GrantUnitTerrainYield.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x236e590
const char * GrantUnitTerrainYield::GetTypeName() {
    /* XP2 assembly
    0x236e590: lea    rax,[rip+0xb2cdea]        # 2e9b381 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5c51>
    0x236e597: ret
    */
    xp2::unimplemented(0x236e590);
}

// XP2 pending 0x236e5a0
void GrantUnitTerrainYield::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x236e5a0: ret
    */
    xp2::unimplemented(0x236e5a0);
}

// XP2 pending 0x24349d0
GrantUnitTerrainYield::~GrantUnitTerrainYield() {
    /* XP2 assembly
    0x24349d0: push   rbx
    0x24349d1: mov    rbx,rdi
    0x24349d4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24349d9: mov    rdi,rbx
    0x24349dc: pop    rbx
    0x24349dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24349d0);
}

// XP2 pending 0x24f1530
GrantUnitTerrainYield::GrantUnitTerrainYield() {
    /* XP2 assembly
    0x24f1530: push   rbx
    0x24f1531: mov    rbx,rdi
    0x24f1534: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24f1539: mov    rax,QWORD PTR [rip+0x16220f8]        # 3b13638 <vtable for GameEffects::Effects::GrantUnitTerrainYield+0xc9ef0>
    0x24f1540: add    rax,0x10
    0x24f1544: mov    QWORD PTR [rbx],rax
    0x24f1547: pop    rbx
    0x24f1548: ret
    */
    xp2::unimplemented(0x24f1530);
}

} // namespace xp2::GameEffects::Effects
