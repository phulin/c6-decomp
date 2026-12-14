#include "xp2/GameEffects/Requirements/PlayerIsAttacking.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x2385e00
void PlayerIsAttacking::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2385e00: ret
    */
    xp2::unimplemented(0x2385e00);
}

// XP2 pending 0x2435240
PlayerIsAttacking::~PlayerIsAttacking() {
    /* XP2 assembly
    0x2435240: push   rbx
    0x2435241: mov    rbx,rdi
    0x2435244: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x2435249: mov    rdi,rbx
    0x243524c: pop    rbx
    0x243524d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2435240);
}

// XP2 pending 0x252c540
PlayerIsAttacking::PlayerIsAttacking() {
    /* XP2 assembly
    0x252c540: push   rbx
    0x252c541: mov    rbx,rdi
    0x252c544: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x252c549: mov    rax,QWORD PTR [rip+0x15eb688]        # 3b17bd8 <vtable for GameEffects::Requirements::PlayerIsAttacking+0xcb0b0>
    0x252c550: add    rax,0x10
    0x252c554: mov    QWORD PTR [rbx],rax
    0x252c557: pop    rbx
    0x252c558: ret
    */
    xp2::unimplemented(0x252c540);
}

} // namespace xp2::GameEffects::Requirements
