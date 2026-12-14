#include "xp2/GameEffects/Effects/GrantPlayerFaithFromRemoveFeature.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x236bbf0
const char * GrantPlayerFaithFromRemoveFeature::GetTypeName() {
    /* XP2 assembly
    0x236bbf0: lea    rax,[rip+0xaa7e67]        # 2e13a5e <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1fae>
    0x236bbf7: ret
    */
    xp2::unimplemented(0x236bbf0);
}

// XP2 pending 0x236bc00
void GrantPlayerFaithFromRemoveFeature::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x236bc00: ret
    */
    xp2::unimplemented(0x236bc00);
}

// XP2 pending 0x2434690
GrantPlayerFaithFromRemoveFeature::~GrantPlayerFaithFromRemoveFeature() {
    /* XP2 assembly
    0x2434690: push   rbx
    0x2434691: mov    rbx,rdi
    0x2434694: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2434699: mov    rdi,rbx
    0x243469c: pop    rbx
    0x243469d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2434690);
}

// XP2 pending 0x24e9c70
GrantPlayerFaithFromRemoveFeature::GrantPlayerFaithFromRemoveFeature() {
    /* XP2 assembly
    0x24e9c70: push   rbx
    0x24e9c71: mov    rbx,rdi
    0x24e9c74: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24e9c79: mov    rax,QWORD PTR [rip+0x1623fb8]        # 3b0dc38 <vtable for GameEffects::Effects::GrantPlayerFaithFromRemoveFeature+0xc5250>
    0x24e9c80: add    rax,0x10
    0x24e9c84: mov    QWORD PTR [rbx],rax
    0x24e9c87: pop    rbx
    0x24e9c88: ret
    */
    xp2::unimplemented(0x24e9c70);
}

} // namespace xp2::GameEffects::Effects
