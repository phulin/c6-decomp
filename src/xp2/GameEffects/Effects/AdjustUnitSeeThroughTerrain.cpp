#include "xp2/GameEffects/Effects/AdjustUnitSeeThroughTerrain.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x235b3b0
const char * AdjustUnitSeeThroughTerrain::GetTypeName() {
    /* XP2 assembly
    0x235b3b0: lea    rax,[rip+0xb3e08b]        # 2e99442 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3d12>
    0x235b3b7: ret
    */
    xp2::unimplemented(0x235b3b0);
}

// XP2 pending 0x235b3c0
void AdjustUnitSeeThroughTerrain::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x235b3c0: ret
    */
    xp2::unimplemented(0x235b3c0);
}

// XP2 pending 0x24336a0
AdjustUnitSeeThroughTerrain::~AdjustUnitSeeThroughTerrain() {
    /* XP2 assembly
    0x24336a0: push   rbx
    0x24336a1: mov    rbx,rdi
    0x24336a4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24336a9: mov    rdi,rbx
    0x24336ac: pop    rbx
    0x24336ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24336a0);
}

// XP2 pending 0x24c8af0
AdjustUnitSeeThroughTerrain::AdjustUnitSeeThroughTerrain() {
    /* XP2 assembly
    0x24c8af0: push   rbx
    0x24c8af1: mov    rbx,rdi
    0x24c8af4: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24c8af9: mov    rax,QWORD PTR [rip+0x1640858]        # 3b09358 <vtable for GameEffects::Effects::AdjustUnitSeeThroughTerrain+0xc4a30>
    0x24c8b00: add    rax,0x10
    0x24c8b04: mov    QWORD PTR [rbx],rax
    0x24c8b07: pop    rbx
    0x24c8b08: ret
    */
    xp2::unimplemented(0x24c8af0);
}

} // namespace xp2::GameEffects::Effects
