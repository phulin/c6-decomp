#include "xp2/GameEffects/Effects/AdjustCityAllowedImprovement.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23a2740
const char * AdjustCityAllowedImprovement::GetTypeName() {
    /* XP2 assembly
    0x23a2740: lea    rax,[rip+0xafb679]        # 2e9ddc0 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8690>
    0x23a2747: ret
    */
    xp2::unimplemented(0x23a2740);
}

// XP2 pending 0x23a2750
void AdjustCityAllowedImprovement::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a2750: ret
    */
    xp2::unimplemented(0x23a2750);
}

// XP2 pending 0x24359b0
AdjustCityAllowedImprovement::~AdjustCityAllowedImprovement() {
    /* XP2 assembly
    0x24359b0: push   rbx
    0x24359b1: mov    rbx,rdi
    0x24359b4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24359b9: mov    rdi,rbx
    0x24359bc: pop    rbx
    0x24359bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24359b0);
}

// XP2 pending 0x25771f0
AdjustCityAllowedImprovement::AdjustCityAllowedImprovement() {
    /* XP2 assembly
    0x25771f0: push   rbx
    0x25771f1: mov    rbx,rdi
    0x25771f4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x25771f9: mov    rax,QWORD PTR [rip+0x15a3e58]        # 3b1b058 <vtable for GameEffects::Effects::AdjustCityAllowedImprovement+0xcabc0>
    0x2577200: add    rax,0x10
    0x2577204: mov    QWORD PTR [rbx],rax
    0x2577207: pop    rbx
    0x2577208: ret
    */
    xp2::unimplemented(0x25771f0);
}

} // namespace xp2::GameEffects::Effects
