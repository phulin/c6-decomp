#include "xp2/GameEffects/Requirements/PlayerIsReligionFounder.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x2386be0
const char * PlayerIsReligionFounder::GetTypeName() {
    /* XP2 assembly
    0x2386be0: lea    rax,[rip+0xa8d661]        # 2e14248 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x2798>
    0x2386be7: ret
    */
    xp2::unimplemented(0x2386be0);
}

// XP2 pending 0x2386bf0
void PlayerIsReligionFounder::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2386bf0: ret
    */
    xp2::unimplemented(0x2386bf0);
}

// XP2 pending 0x24352c0
PlayerIsReligionFounder::~PlayerIsReligionFounder() {
    /* XP2 assembly
    0x24352c0: push   rbx
    0x24352c1: mov    rbx,rdi
    0x24352c4: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x24352c9: mov    rdi,rbx
    0x24352cc: pop    rbx
    0x24352cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24352c0);
}

// XP2 pending 0x2530550
PlayerIsReligionFounder::PlayerIsReligionFounder() {
    /* XP2 assembly
    0x2530550: push   rbx
    0x2530551: mov    rbx,rdi
    0x2530554: call   1ec2360 <GameEffects::Requirements::SimpleRequirement::SimpleRequirement()@plt>
    0x2530559: mov    rax,QWORD PTR [rip+0x15ec160]        # 3b1c6c0 <vtable for GameEffects::Requirements::PlayerIsReligionFounder+0xcf798>
    0x2530560: add    rax,0x10
    0x2530564: mov    QWORD PTR [rbx],rax
    0x2530567: pop    rbx
    0x2530568: ret
    */
    xp2::unimplemented(0x2530550);
}

} // namespace xp2::GameEffects::Requirements
