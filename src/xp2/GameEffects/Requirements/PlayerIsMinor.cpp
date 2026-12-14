#include "xp2/GameEffects/Requirements/PlayerIsMinor.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x2386490
void PlayerIsMinor::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2386490: ret
    */
    xp2::unimplemented(0x2386490);
}

// XP2 pending 0x24352a0
PlayerIsMinor::~PlayerIsMinor() {
    /* XP2 assembly
    0x24352a0: push   rbx
    0x24352a1: mov    rbx,rdi
    0x24352a4: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x24352a9: mov    rdi,rbx
    0x24352ac: pop    rbx
    0x24352ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24352a0);
}

// XP2 pending 0x252ed20
PlayerIsMinor::PlayerIsMinor() {
    /* XP2 assembly
    0x252ed20: push   rbx
    0x252ed21: mov    rbx,rdi
    0x252ed24: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x252ed29: mov    rax,QWORD PTR [rip+0x15e1c18]        # 3b10948 <vtable for GameEffects::Requirements::PlayerIsMinor+0xc3b40>
    0x252ed30: add    rax,0x10
    0x252ed34: mov    QWORD PTR [rbx],rax
    0x252ed37: pop    rbx
    0x252ed38: ret
    */
    xp2::unimplemented(0x252ed20);
}

} // namespace xp2::GameEffects::Requirements
