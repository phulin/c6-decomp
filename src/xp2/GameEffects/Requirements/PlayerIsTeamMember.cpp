#include "xp2/GameEffects/Requirements/PlayerIsTeamMember.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x2386fc0
void PlayerIsTeamMember::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2386fc0: ret
    */
    xp2::unimplemented(0x2386fc0);
}

// XP2 pending 0x24352e0
PlayerIsTeamMember::~PlayerIsTeamMember() {
    /* XP2 assembly
    0x24352e0: push   rbx
    0x24352e1: mov    rbx,rdi
    0x24352e4: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x24352e9: mov    rdi,rbx
    0x24352ec: pop    rbx
    0x24352ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24352e0);
}

// XP2 pending 0x2531750
PlayerIsTeamMember::PlayerIsTeamMember() {
    /* XP2 assembly
    0x2531750: push   rbx
    0x2531751: mov    rbx,rdi
    0x2531754: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x2531759: mov    rax,QWORD PTR [rip+0x15d6b38]        # 3b08298 <vtable for GameEffects::Requirements::PlayerIsTeamMember+0xbb260>
    0x2531760: add    rax,0x10
    0x2531764: mov    QWORD PTR [rbx],rax
    0x2531767: pop    rbx
    0x2531768: ret
    */
    xp2::unimplemented(0x2531750);
}

} // namespace xp2::GameEffects::Requirements
