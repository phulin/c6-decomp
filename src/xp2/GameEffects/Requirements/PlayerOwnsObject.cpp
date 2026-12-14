#include "xp2/GameEffects/Requirements/PlayerOwnsObject.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23886c0
void PlayerOwnsObject::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23886c0: ret
    */
    xp2::unimplemented(0x23886c0);
}

// XP2 pending 0x2435340
PlayerOwnsObject::~PlayerOwnsObject() {
    /* XP2 assembly
    0x2435340: push   rbx
    0x2435341: mov    rbx,rdi
    0x2435344: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x2435349: mov    rdi,rbx
    0x243534c: pop    rbx
    0x243534d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2435340);
}

// XP2 pending 0x25357a0
PlayerOwnsObject::PlayerOwnsObject() {
    /* XP2 assembly
    0x25357a0: push   rbx
    0x25357a1: mov    rbx,rdi
    0x25357a4: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x25357a9: mov    rax,QWORD PTR [rip+0x15df8d8]        # 3b15088 <vtable for GameEffects::Requirements::PlayerOwnsObject+0xc7d10>
    0x25357b0: add    rax,0x10
    0x25357b4: mov    QWORD PTR [rbx],rax
    0x25357b7: pop    rbx
    0x25357b8: ret
    */
    xp2::unimplemented(0x25357a0);
}

} // namespace xp2::GameEffects::Requirements
