#include "xp2/GameEffects/Effects/GrantFreeResourceVisibility.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x236af20
const char * GrantFreeResourceVisibility::GetTypeName() {
    /* XP2 assembly
    0x236af20: lea    rax,[rip+0xaa8acd]        # 2e139f4 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1f44>
    0x236af27: ret
    */
    xp2::unimplemented(0x236af20);
}

// XP2 pending 0x236af30
void GrantFreeResourceVisibility::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x236af30: ret
    */
    xp2::unimplemented(0x236af30);
}

// XP2 pending 0x2434530
GrantFreeResourceVisibility::~GrantFreeResourceVisibility() {
    /* XP2 assembly
    0x2434530: push   rbx
    0x2434531: mov    rbx,rdi
    0x2434534: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2434539: mov    rdi,rbx
    0x243453c: pop    rbx
    0x243453d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2434530);
}

// XP2 pending 0x24e7050
GrantFreeResourceVisibility::GrantFreeResourceVisibility() {
    /* XP2 assembly
    0x24e7050: push   rbx
    0x24e7051: mov    rbx,rdi
    0x24e7054: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24e7059: mov    rax,QWORD PTR [rip+0x1629980]        # 3b109e0 <vtable for GameEffects::Effects::GrantFreeResourceVisibility+0xc84e8>
    0x24e7060: add    rax,0x10
    0x24e7064: mov    QWORD PTR [rbx],rax
    0x24e7067: pop    rbx
    0x24e7068: ret
    */
    xp2::unimplemented(0x24e7050);
}

} // namespace xp2::GameEffects::Effects
