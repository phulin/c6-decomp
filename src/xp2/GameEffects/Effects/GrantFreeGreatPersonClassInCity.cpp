#include "xp2/GameEffects/Effects/GrantFreeGreatPersonClassInCity.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x236ab40
const char * GrantFreeGreatPersonClassInCity::GetTypeName() {
    /* XP2 assembly
    0x236ab40: lea    rax,[rip+0xaa8e60]        # 2e139a7 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1ef7>
    0x236ab47: ret
    */
    xp2::unimplemented(0x236ab40);
}

// XP2 pending 0x236ab50
void GrantFreeGreatPersonClassInCity::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x236ab50: ret
    */
    xp2::unimplemented(0x236ab50);
}

// XP2 pending 0x24344d0
GrantFreeGreatPersonClassInCity::~GrantFreeGreatPersonClassInCity() {
    /* XP2 assembly
    0x24344d0: push   rbx
    0x24344d1: mov    rbx,rdi
    0x24344d4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24344d9: mov    rdi,rbx
    0x24344dc: pop    rbx
    0x24344dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24344d0);
}

// XP2 pending 0x24e6030
GrantFreeGreatPersonClassInCity::GrantFreeGreatPersonClassInCity() {
    /* XP2 assembly
    0x24e6030: push   rbx
    0x24e6031: mov    rbx,rdi
    0x24e6034: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24e6039: mov    rax,QWORD PTR [rip+0x1630e18]        # 3b16e58 <vtable for GameEffects::Effects::GrantFreeGreatPersonClassInCity+0xceb40>
    0x24e6040: add    rax,0x10
    0x24e6044: mov    QWORD PTR [rbx],rax
    0x24e6047: pop    rbx
    0x24e6048: ret
    */
    xp2::unimplemented(0x24e6030);
}

} // namespace xp2::GameEffects::Effects
