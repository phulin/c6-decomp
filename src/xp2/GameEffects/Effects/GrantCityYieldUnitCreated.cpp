#include "xp2/GameEffects/Effects/GrantCityYieldUnitCreated.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2369f70
const char * GrantCityYieldUnitCreated::GetTypeName() {
    /* XP2 assembly
    0x2369f70: lea    rax,[rip+0xaa99e0]        # 2e13957 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1ea7>
    0x2369f77: ret
    */
    xp2::unimplemented(0x2369f70);
}

// XP2 pending 0x2369f80
void GrantCityYieldUnitCreated::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2369f80: ret
    */
    xp2::unimplemented(0x2369f80);
}

// XP2 pending 0x2434410
GrantCityYieldUnitCreated::~GrantCityYieldUnitCreated() {
    /* XP2 assembly
    0x2434410: push   rbx
    0x2434411: mov    rbx,rdi
    0x2434414: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2434419: mov    rdi,rbx
    0x243441c: pop    rbx
    0x243441d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2434410);
}

// XP2 pending 0x24e3f00
GrantCityYieldUnitCreated::GrantCityYieldUnitCreated() {
    /* XP2 assembly
    0x24e3f00: push   rbx
    0x24e3f01: mov    rbx,rdi
    0x24e3f04: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24e3f09: mov    rax,QWORD PTR [rip+0x1636008]        # 3b19f18 <vtable for GameEffects::Effects::GrantCityYieldUnitCreated+0xd1fc0>
    0x24e3f10: add    rax,0x10
    0x24e3f14: mov    QWORD PTR [rbx],rax
    0x24e3f17: pop    rbx
    0x24e3f18: ret
    */
    xp2::unimplemented(0x24e3f00);
}

} // namespace xp2::GameEffects::Effects
