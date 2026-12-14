#include "xp2/GameEffects/Effects/GrantFreeResourceInCity.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x236ade0
const char * GrantFreeResourceInCity::GetTypeName() {
    /* XP2 assembly
    0x236ade0: lea    rax,[rip+0xb30142]        # 2e9af29 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x57f9>
    0x236ade7: ret
    */
    xp2::unimplemented(0x236ade0);
}

// XP2 pending 0x236adf0
void GrantFreeResourceInCity::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x236adf0: ret
    */
    xp2::unimplemented(0x236adf0);
}

// XP2 pending 0x2434510
GrantFreeResourceInCity::~GrantFreeResourceInCity() {
    /* XP2 assembly
    0x2434510: push   rbx
    0x2434511: mov    rbx,rdi
    0x2434514: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2434519: mov    rdi,rbx
    0x243451c: pop    rbx
    0x243451d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2434510);
}

// XP2 pending 0x24e6af0
GrantFreeResourceInCity::GrantFreeResourceInCity() {
    /* XP2 assembly
    0x24e6af0: push   rbx
    0x24e6af1: mov    rbx,rdi
    0x24e6af4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24e6af9: mov    rax,QWORD PTR [rip+0x16344f8]        # 3b1aff8 <vtable for GameEffects::Effects::GrantFreeResourceInCity+0xd2ba0>
    0x24e6b00: add    rax,0x10
    0x24e6b04: mov    QWORD PTR [rbx],rax
    0x24e6b07: pop    rbx
    0x24e6b08: ret
    */
    xp2::unimplemented(0x24e6af0);
}

} // namespace xp2::GameEffects::Effects
