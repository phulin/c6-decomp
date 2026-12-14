#include "xp2/GameEffects/Effects/AdjustAllDistrictsPurchaseCost.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23cd130
const char * AdjustAllDistrictsPurchaseCost::GetTypeName() {
    /* XP2 assembly
    0x23cd130: lea    rax,[rip+0xad4ee0]        # 2ea2017 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xc8e7>
    0x23cd137: ret
    */
    xp2::unimplemented(0x23cd130);
}

// XP2 pending 0x23cd140
void AdjustAllDistrictsPurchaseCost::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23cd140: ret
    */
    xp2::unimplemented(0x23cd140);
}

// XP2 pending 0x2437380
AdjustAllDistrictsPurchaseCost::~AdjustAllDistrictsPurchaseCost() {
    /* XP2 assembly
    0x2437380: push   rbx
    0x2437381: mov    rbx,rdi
    0x2437384: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437389: mov    rdi,rbx
    0x243738c: pop    rbx
    0x243738d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2437380);
}

// XP2 pending 0x25e3e80
AdjustAllDistrictsPurchaseCost::AdjustAllDistrictsPurchaseCost() {
    /* XP2 assembly
    0x25e3e80: push   rbx
    0x25e3e81: mov    rbx,rdi
    0x25e3e84: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x25e3e89: mov    rax,QWORD PTR [rip+0x153d0a0]        # 3b20f30 <vtable for GameEffects::Effects::AdjustAllDistrictsPurchaseCost+0xc9078>
    0x25e3e90: add    rax,0x10
    0x25e3e94: mov    QWORD PTR [rbx],rax
    0x25e3e97: pop    rbx
    0x25e3e98: ret
    */
    xp2::unimplemented(0x25e3e80);
}

} // namespace xp2::GameEffects::Effects
