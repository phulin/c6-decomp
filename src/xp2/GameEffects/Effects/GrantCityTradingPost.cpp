#include "xp2/GameEffects/Effects/GrantCityTradingPost.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2369d60
const char * GrantCityTradingPost::GetTypeName() {
    /* XP2 assembly
    0x2369d60: lea    rax,[rip+0xb310a3]        # 2e9ae0a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x56da>
    0x2369d67: ret
    */
    xp2::unimplemented(0x2369d60);
}

// XP2 pending 0x2369d70
void GrantCityTradingPost::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2369d70: ret
    */
    xp2::unimplemented(0x2369d70);
}

// XP2 pending 0x24343d0
GrantCityTradingPost::~GrantCityTradingPost() {
    /* XP2 assembly
    0x24343d0: push   rbx
    0x24343d1: mov    rbx,rdi
    0x24343d4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24343d9: mov    rdi,rbx
    0x24343dc: pop    rbx
    0x24343dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24343d0);
}

// XP2 pending 0x24e3440
GrantCityTradingPost::GrantCityTradingPost() {
    /* XP2 assembly
    0x24e3440: push   rbx
    0x24e3441: mov    rbx,rdi
    0x24e3444: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24e3449: mov    rax,QWORD PTR [rip+0x162a6a8]        # 3b0daf8 <vtable for GameEffects::Effects::GrantCityTradingPost+0xc5ce0>
    0x24e3450: add    rax,0x10
    0x24e3454: mov    QWORD PTR [rbx],rax
    0x24e3457: pop    rbx
    0x24e3458: ret
    */
    xp2::unimplemented(0x24e3440);
}

} // namespace xp2::GameEffects::Effects
