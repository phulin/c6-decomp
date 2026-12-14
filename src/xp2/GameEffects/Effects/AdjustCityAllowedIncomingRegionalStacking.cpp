#include "xp2/GameEffects/Effects/AdjustCityAllowedIncomingRegionalStacking.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23a2810
const char * AdjustCityAllowedIncomingRegionalStacking::GetTypeName() {
    /* XP2 assembly
    0x23a2810: lea    rax,[rip+0xafb5d0]        # 2e9dde7 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x86b7>
    0x23a2817: ret
    */
    xp2::unimplemented(0x23a2810);
}

// XP2 pending 0x23a2820
void AdjustCityAllowedIncomingRegionalStacking::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a2820: ret
    */
    xp2::unimplemented(0x23a2820);
}

// XP2 pending 0x24359d0
AdjustCityAllowedIncomingRegionalStacking::~AdjustCityAllowedIncomingRegionalStacking() {
    /* XP2 assembly
    0x24359d0: push   rbx
    0x24359d1: mov    rbx,rdi
    0x24359d4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24359d9: mov    rdi,rbx
    0x24359dc: pop    rbx
    0x24359dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24359d0);
}

// XP2 pending 0x2577750
AdjustCityAllowedIncomingRegionalStacking::AdjustCityAllowedIncomingRegionalStacking() {
    /* XP2 assembly
    0x2577750: push   rbx
    0x2577751: mov    rbx,rdi
    0x2577754: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x2577759: mov    rax,QWORD PTR [rip+0x1599030]        # 3b10790 <vtable for GameEffects::Effects::AdjustCityAllowedIncomingRegionalStacking+0xc0258>
    0x2577760: add    rax,0x10
    0x2577764: mov    QWORD PTR [rbx],rax
    0x2577767: pop    rbx
    0x2577768: ret
    */
    xp2::unimplemented(0x2577750);
}

} // namespace xp2::GameEffects::Effects
