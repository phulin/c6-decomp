#include "xp2/GameEffects/Effects/AdjustAllBuildingsPurchaseCost.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23a17c0
const char * AdjustAllBuildingsPurchaseCost::GetTypeName() {
    /* XP2 assembly
    0x23a17c0: lea    rax,[rip+0xafc524]        # 2e9dceb <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x85bb>
    0x23a17c7: ret
    */
    xp2::unimplemented(0x23a17c0);
}

// XP2 pending 0x23a17d0
void AdjustAllBuildingsPurchaseCost::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a17d0: ret
    */
    xp2::unimplemented(0x23a17d0);
}

// XP2 pending 0x2435830
AdjustAllBuildingsPurchaseCost::~AdjustAllBuildingsPurchaseCost() {
    /* XP2 assembly
    0x2435830: push   rbx
    0x2435831: mov    rbx,rdi
    0x2435834: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2435839: mov    rdi,rbx
    0x243583c: pop    rbx
    0x243583d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2435830);
}

// XP2 pending 0x2574170
AdjustAllBuildingsPurchaseCost::AdjustAllBuildingsPurchaseCost() {
    /* XP2 assembly
    0x2574170: push   rbx
    0x2574171: mov    rbx,rdi
    0x2574174: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x2574179: mov    rax,QWORD PTR [rip+0x1592ad0]        # 3b06c50 <vtable for GameEffects::Effects::AdjustAllBuildingsPurchaseCost+0xb6d38>
    0x2574180: add    rax,0x10
    0x2574184: mov    QWORD PTR [rbx],rax
    0x2574187: pop    rbx
    0x2574188: ret
    */
    xp2::unimplemented(0x2574170);
}

} // namespace xp2::GameEffects::Effects
