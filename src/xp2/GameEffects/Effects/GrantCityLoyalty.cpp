#include "xp2/GameEffects/Effects/GrantCityLoyalty.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23ae0e0
const char * GrantCityLoyalty::GetTypeName() {
    /* XP2 assembly
    0x23ae0e0: lea    rax,[rip+0xaf13e9]        # 2e9f4d0 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9da0>
    0x23ae0e7: ret
    */
    xp2::unimplemented(0x23ae0e0);
}

// XP2 pending 0x23ae0f0
void GrantCityLoyalty::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23ae0f0: ret
    */
    xp2::unimplemented(0x23ae0f0);
}

// XP2 pending 0x2436d30
GrantCityLoyalty::~GrantCityLoyalty() {
    /* XP2 assembly
    0x2436d30: push   rbx
    0x2436d31: mov    rbx,rdi
    0x2436d34: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2436d39: mov    rdi,rbx
    0x2436d3c: pop    rbx
    0x2436d3d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2436d30);
}

// XP2 pending 0x25a0f40
GrantCityLoyalty::GrantCityLoyalty() {
    /* XP2 assembly
    0x25a0f40: push   rbx
    0x25a0f41: mov    rbx,rdi
    0x25a0f44: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x25a0f49: mov    rax,QWORD PTR [rip+0x157a0b0]        # 3b1b000 <vtable for GameEffects::Effects::GrantCityLoyalty+0xc5c98>
    0x25a0f50: add    rax,0x10
    0x25a0f54: mov    QWORD PTR [rbx],rax
    0x25a0f57: add    rbx,0x8
    0x25a0f5b: mov    rdi,rbx
    0x25a0f5e: pop    rbx
    0x25a0f5f: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    xp2::unimplemented(0x25a0f40);
}

} // namespace xp2::GameEffects::Effects
