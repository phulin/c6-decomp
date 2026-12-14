#include "xp2/GameEffects/Effects/AdjustPlayerWarmongerMultiplier.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23a83c0
const char * AdjustPlayerWarmongerMultiplier::GetTypeName() {
    /* XP2 assembly
    0x23a83c0: lea    rax,[rip+0xaf693c]        # 2e9ed03 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x95d3>
    0x23a83c7: ret
    */
    xp2::unimplemented(0x23a83c0);
}

// XP2 pending 0x23a83d0
void AdjustPlayerWarmongerMultiplier::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a83d0: ret
    */
    xp2::unimplemented(0x23a83d0);
}

// XP2 pending 0x24363b0
AdjustPlayerWarmongerMultiplier::~AdjustPlayerWarmongerMultiplier() {
    /* XP2 assembly
    0x24363b0: push   rbx
    0x24363b1: mov    rbx,rdi
    0x24363b4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24363b9: mov    rdi,rbx
    0x24363bc: pop    rbx
    0x24363bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24363b0);
}

} // namespace xp2::GameEffects::Effects
