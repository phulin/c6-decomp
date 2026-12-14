#include "xp2/GameEffects/Requirements/PlayerInJointEmergency.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23f3710
const char * PlayerInJointEmergency::GetTypeName() {
    /* XP2 assembly
    0x23f3710: lea    rax,[rip+0xab1e58]        # 2ea556f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xfe3f>
    0x23f3717: ret
    */
    xp2::unimplemented(0x23f3710);
}

// XP2 pending 0x23f3720
void PlayerInJointEmergency::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23f3720: ret
    */
    xp2::unimplemented(0x23f3720);
}

// XP2 pending 0x23f38a0
// XP2 pending 0x23f3920
PlayerInJointEmergency::~PlayerInJointEmergency() {
    /* XP2 assembly
    0x23f38a0: push   r15
    0x23f38a2: push   r14
    0x23f38a4: push   rbx
    0x23f38a5: mov    r15,rdi
    0x23f38a8: mov    rax,QWORD PTR [rip+0x1728249]        # 3b1baf8 <vtable for GameEffects::Requirements::PlayerInJointEmergency+0xe3958>
    0x23f38af: add    rax,0x10
    0x23f38b3: mov    QWORD PTR [r15],rax
    0x23f38b6: lea    r14,[r15+0x98]
    0x23f38bd: mov    rdi,r14
    0x23f38c0: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23f38c5: lea    rbx,[r15+0xa8]
    0x23f38cc: mov    rdi,rbx
    0x23f38cf: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23f38d4: mov    rdi,rbx
    0x23f38d7: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23f38dc: mov    rdi,r14
    0x23f38df: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23f38e4: mov    rdi,r15
    0x23f38e7: pop    rbx
    0x23f38e8: pop    r14
    0x23f38ea: pop    r15
    0x23f38ec: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23f38f1: mov    rbx,rax
    0x23f38f4: lea    rdi,[r15+0xa8]
    0x23f38fb: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23f3900: mov    rdi,r14
    0x23f3903: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23f3908: mov    rdi,r15
    0x23f390b: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23f3910: mov    rdi,rbx
    0x23f3913: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x23f3920: push   rbx
    0x23f3921: mov    rbx,rdi
    0x23f3924: call   1e901a0 <GameEffects::Requirements::PlayerInJointEmergency::~PlayerInJointEmergency()@plt>
    0x23f3929: mov    rdi,rbx
    0x23f392c: pop    rbx
    0x23f392d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x23f38a0);
}

} // namespace xp2::GameEffects::Requirements
