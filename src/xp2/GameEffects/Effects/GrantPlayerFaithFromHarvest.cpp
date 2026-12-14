#include "xp2/GameEffects/Effects/GrantPlayerFaithFromHarvest.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x236bb10
const char * GrantPlayerFaithFromHarvest::GetTypeName() {
    /* XP2 assembly
    0x236bb10: lea    rax,[rip+0xaa7f20]        # 2e13a37 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1f87>
    0x236bb17: ret
    */
    xp2::unimplemented(0x236bb10);
}

// XP2 pending 0x236bb20
void GrantPlayerFaithFromHarvest::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x236bb20: ret
    */
    xp2::unimplemented(0x236bb20);
}

// XP2 pending 0x2434670
GrantPlayerFaithFromHarvest::~GrantPlayerFaithFromHarvest() {
    /* XP2 assembly
    0x2434670: push   rbx
    0x2434671: mov    rbx,rdi
    0x2434674: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2434679: mov    rdi,rbx
    0x243467c: pop    rbx
    0x243467d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2434670);
}

// XP2 pending 0x24e9710
GrantPlayerFaithFromHarvest::GrantPlayerFaithFromHarvest() {
    /* XP2 assembly
    0x24e9710: push   rbx
    0x24e9711: mov    rbx,rdi
    0x24e9714: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24e9719: mov    rax,QWORD PTR [rip+0x16331f8]        # 3b1c918 <vtable for GameEffects::Effects::GrantPlayerFaithFromHarvest+0xd3fd0>
    0x24e9720: add    rax,0x10
    0x24e9724: mov    QWORD PTR [rbx],rax
    0x24e9727: pop    rbx
    0x24e9728: ret
    */
    xp2::unimplemented(0x24e9710);
}

} // namespace xp2::GameEffects::Effects
