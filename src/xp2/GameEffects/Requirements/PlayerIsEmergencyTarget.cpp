#include "xp2/GameEffects/Requirements/PlayerIsEmergencyTarget.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23bf640
void PlayerIsEmergencyTarget::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23bf640: ret
    */
    xp2::unimplemented(0x23bf640);
}

// XP2 pending 0x2437150
PlayerIsEmergencyTarget::~PlayerIsEmergencyTarget() {
    /* XP2 assembly
    0x2437150: push   rbx
    0x2437151: mov    rbx,rdi
    0x2437154: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x2437159: mov    rdi,rbx
    0x243715c: pop    rbx
    0x243715d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2437150);
}

// XP2 pending 0x25c9e30
PlayerIsEmergencyTarget::PlayerIsEmergencyTarget() {
    /* XP2 assembly
    0x25c9e30: push   rbx
    0x25c9e31: mov    rbx,rdi
    0x25c9e34: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x25c9e39: mov    rax,QWORD PTR [rip+0x15515c0]        # 3b1b400 <vtable for GameEffects::Requirements::PlayerIsEmergencyTarget+0xc45a8>
    0x25c9e40: add    rax,0x10
    0x25c9e44: mov    QWORD PTR [rbx],rax
    0x25c9e47: pop    rbx
    0x25c9e48: ret
    */
    xp2::unimplemented(0x25c9e30);
}

} // namespace xp2::GameEffects::Requirements
