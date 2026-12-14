#include "xp2/GameEffects/Effects/GrantFreeUnitInCity.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x236b380
const char * GrantFreeUnitInCity::GetTypeName() {
    /* XP2 assembly
    0x236b380: lea    rax,[rip+0xaa8769]        # 2e13af0 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x2040>
    0x236b387: ret
    */
    xp2::unimplemented(0x236b380);
}

// XP2 pending 0x236b390
void GrantFreeUnitInCity::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x236b390: ret
    */
    xp2::unimplemented(0x236b390);
}

// XP2 pending 0x24345c0
GrantFreeUnitInCity::~GrantFreeUnitInCity() {
    /* XP2 assembly
    0x24345c0: push   rbx
    0x24345c1: mov    rbx,rdi
    0x24345c4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24345c9: mov    rdi,rbx
    0x24345cc: pop    rbx
    0x24345cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24345c0);
}

// XP2 pending 0x24e81b0
GrantFreeUnitInCity::GrantFreeUnitInCity() {
    /* XP2 assembly
    0x24e81b0: push   rbx
    0x24e81b1: mov    rbx,rdi
    0x24e81b4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24e81b9: mov    rax,QWORD PTR [rip+0x16332b0]        # 3b1b470 <vtable for GameEffects::Effects::GrantFreeUnitInCity+0xd2d98>
    0x24e81c0: add    rax,0x10
    0x24e81c4: mov    QWORD PTR [rbx],rax
    0x24e81c7: pop    rbx
    0x24e81c8: ret
    */
    xp2::unimplemented(0x24e81b0);
}

} // namespace xp2::GameEffects::Effects
