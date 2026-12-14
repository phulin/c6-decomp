#include "xp2/GameEffects/Effects/AdjustTerrainYieldFromAdjacentImprovements.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23d6e10
const char * AdjustTerrainYieldFromAdjacentImprovements::GetTypeName() {
    /* XP2 assembly
    0x23d6e10: lea    rax,[rip+0xaccc19]        # 2ea3a30 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe300>
    0x23d6e17: ret
    */
    xp2::unimplemented(0x23d6e10);
}

// XP2 pending 0x23d6e20
void AdjustTerrainYieldFromAdjacentImprovements::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d6e20: ret
    */
    xp2::unimplemented(0x23d6e20);
}

// XP2 pending 0x2438360
AdjustTerrainYieldFromAdjacentImprovements::~AdjustTerrainYieldFromAdjacentImprovements() {
    /* XP2 assembly
    0x2438360: push   rbx
    0x2438361: mov    rbx,rdi
    0x2438364: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2438369: mov    rdi,rbx
    0x243836c: pop    rbx
    0x243836d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2438360);
}

// XP2 pending 0x260d7e0
AdjustTerrainYieldFromAdjacentImprovements::AdjustTerrainYieldFromAdjacentImprovements() {
    /* XP2 assembly
    0x260d7e0: push   rbx
    0x260d7e1: mov    rbx,rdi
    0x260d7e4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x260d7e9: mov    rax,QWORD PTR [rip+0x1500ee8]        # 3b0e6d8 <vtable for GameEffects::Effects::AdjustTerrainYieldFromAdjacentImprovements+0xb1b50>
    0x260d7f0: add    rax,0x10
    0x260d7f4: mov    QWORD PTR [rbx],rax
    0x260d7f7: pop    rbx
    0x260d7f8: ret
    */
    xp2::unimplemented(0x260d7e0);
}

} // namespace xp2::GameEffects::Effects
