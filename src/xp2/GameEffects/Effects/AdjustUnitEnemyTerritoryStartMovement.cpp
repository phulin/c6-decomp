#include "xp2/GameEffects/Effects/AdjustUnitEnemyTerritoryStartMovement.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23d7d70
const char * AdjustUnitEnemyTerritoryStartMovement::GetTypeName() {
    /* XP2 assembly
    0x23d7d70: lea    rax,[rip+0xacbf46]        # 2ea3cbd <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe58d>
    0x23d7d77: ret
    */
    xp2::unimplemented(0x23d7d70);
}

// XP2 pending 0x23d7d80
void AdjustUnitEnemyTerritoryStartMovement::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d7d80: ret
    */
    xp2::unimplemented(0x23d7d80);
}

// XP2 pending 0x2438570
AdjustUnitEnemyTerritoryStartMovement::~AdjustUnitEnemyTerritoryStartMovement() {
    /* XP2 assembly
    0x2438570: push   rbx
    0x2438571: mov    rbx,rdi
    0x2438574: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2438579: mov    rdi,rbx
    0x243857c: pop    rbx
    0x243857d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2438570);
}

// XP2 pending 0x2612880
AdjustUnitEnemyTerritoryStartMovement::AdjustUnitEnemyTerritoryStartMovement() {
    /* XP2 assembly
    0x2612880: push   rbx
    0x2612881: mov    rbx,rdi
    0x2612884: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x2612889: mov    rax,QWORD PTR [rip+0x1506438]        # 3b18cc8 <vtable for GameEffects::Effects::AdjustUnitEnemyTerritoryStartMovement+0xbb7e0>
    0x2612890: add    rax,0x10
    0x2612894: mov    QWORD PTR [rbx],rax
    0x2612897: pop    rbx
    0x2612898: ret
    */
    xp2::unimplemented(0x2612880);
}

} // namespace xp2::GameEffects::Effects
