#include "xp2/GameEffects/Effects/GrantCityRoadToCapital.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2369cb0
const char * GrantCityRoadToCapital::GetTypeName() {
    /* XP2 assembly
    0x2369cb0: lea    rax,[rip+0xb31131]        # 2e9ade8 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x56b8>
    0x2369cb7: ret
    */
    xp2::unimplemented(0x2369cb0);
}

// XP2 pending 0x2369cc0
void GrantCityRoadToCapital::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2369cc0: ret
    */
    xp2::unimplemented(0x2369cc0);
}

// XP2 pending 0x24343b0
GrantCityRoadToCapital::~GrantCityRoadToCapital() {
    /* XP2 assembly
    0x24343b0: push   rbx
    0x24343b1: mov    rbx,rdi
    0x24343b4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24343b9: mov    rdi,rbx
    0x24343bc: pop    rbx
    0x24343bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24343b0);
}

// XP2 pending 0x24e2f00
GrantCityRoadToCapital::GrantCityRoadToCapital() {
    /* XP2 assembly
    0x24e2f00: push   rbx
    0x24e2f01: mov    rbx,rdi
    0x24e2f04: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24e2f09: mov    rax,QWORD PTR [rip+0x163b690]        # 3b1e5a0 <vtable for GameEffects::Effects::GrantCityRoadToCapital+0xd6828>
    0x24e2f10: add    rax,0x10
    0x24e2f14: mov    QWORD PTR [rbx],rax
    0x24e2f17: pop    rbx
    0x24e2f18: ret
    */
    xp2::unimplemented(0x24e2f00);
}

} // namespace xp2::GameEffects::Effects
