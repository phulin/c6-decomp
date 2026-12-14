#include "xp2/GameEffects/Requirements/PlayerIsSameSex.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23bfd10
void PlayerIsSameSex::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23bfd10: ret
    */
    xp2::unimplemented(0x23bfd10);
}

// XP2 pending 0x2437170
PlayerIsSameSex::~PlayerIsSameSex() {
    /* XP2 assembly
    0x2437170: push   rbx
    0x2437171: mov    rbx,rdi
    0x2437174: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2437179: mov    rdi,rbx
    0x243717c: pop    rbx
    0x243717d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2437170);
}

// XP2 pending 0x25cb650
PlayerIsSameSex::PlayerIsSameSex() {
    /* XP2 assembly
    0x25cb650: push   rbx
    0x25cb651: mov    rbx,rdi
    0x25cb654: call   1ec2360 <GameEffects::Requirements::SimpleRequirement::SimpleRequirement()@plt>
    0x25cb659: mov    rax,QWORD PTR [rip+0x1547760]        # 3b12dc0 <vtable for GameEffects::Requirements::PlayerIsSameSex+0xbbe48>
    0x25cb660: add    rax,0x10
    0x25cb664: mov    QWORD PTR [rbx],rax
    0x25cb667: pop    rbx
    0x25cb668: ret
    */
    xp2::unimplemented(0x25cb650);
}

} // namespace xp2::GameEffects::Requirements
