#include "xp2/GameEffects/Effects/AdjustDistrictYieldBasedOnAdjacencyBonus.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x234aeb0
const char * AdjustDistrictYieldBasedOnAdjacencyBonus::GetTypeName() {
    /* XP2 assembly
    0x234aeb0: lea    rax,[rip+0xb4cb66]        # 2e97a1d <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x22ed>
    0x234aeb7: ret
    */
    xp2::unimplemented(0x234aeb0);
}

// XP2 pending 0x234aec0
void AdjustDistrictYieldBasedOnAdjacencyBonus::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234aec0: ret
    */
    xp2::unimplemented(0x234aec0);
}

// XP2 pending 0x2431a00
AdjustDistrictYieldBasedOnAdjacencyBonus::~AdjustDistrictYieldBasedOnAdjacencyBonus() {
    /* XP2 assembly
    0x2431a00: push   rbx
    0x2431a01: mov    rbx,rdi
    0x2431a04: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431a09: mov    rdi,rbx
    0x2431a0c: pop    rbx
    0x2431a0d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2431a00);
}

// XP2 pending 0x2485430
AdjustDistrictYieldBasedOnAdjacencyBonus::AdjustDistrictYieldBasedOnAdjacencyBonus() {
    /* XP2 assembly
    0x2485430: push   rbx
    0x2485431: mov    rbx,rdi
    0x2485434: call   1f9d890 <GameEffects::Effects::DistrictEffect::DistrictEffect()@plt>
    0x2485439: mov    rax,QWORD PTR [rip+0x168dfc8]        # 3b13408 <vtable for GameEffects::Effects::AdjustDistrictYieldBasedOnAdjacencyBonus+0xd6640>
    0x2485440: add    rax,0x10
    0x2485444: mov    QWORD PTR [rbx],rax
    0x2485447: pop    rbx
    0x2485448: ret
    */
    xp2::unimplemented(0x2485430);
}

} // namespace xp2::GameEffects::Effects
