#include "xp2/GameEffects/Requirements/UnitPlotHasNationalPark.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23f4530
void UnitPlotHasNationalPark::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23f4530: ret
    */
    xp2::unimplemented(0x23f4530);
}

// XP2 pending 0x23f48a0
UnitPlotHasNationalPark::~UnitPlotHasNationalPark() {
    /* XP2 assembly
    0x23f48a0: push   rbx
    0x23f48a1: mov    rbx,rdi
    0x23f48a4: call   1f7a110 <GameEffects::Requirements::UnitPlotHasNationalPark::~UnitPlotHasNationalPark()@plt>
    0x23f48a9: mov    rdi,rbx
    0x23f48ac: pop    rbx
    0x23f48ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x23f48a0);
}

} // namespace xp2::GameEffects::Requirements
