#include "xp2/GameEffects/Requirements/DeclaredFriend.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23783d0
void DeclaredFriend::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23783d0: ret
    */
    xp2::unimplemented(0x23783d0);
}

// XP2 pending 0x2378520
// XP2 pending 0x23785a0
DeclaredFriend::~DeclaredFriend() {
    /* XP2 assembly
    0x2378520: push   r15
    0x2378522: push   r14
    0x2378524: push   rbx
    0x2378525: mov    r15,rdi
    0x2378528: mov    rax,QWORD PTR [rip+0x179fbc1]        # 3b180f0 <vtable for GameEffects::Requirements::DeclaredFriend+0xed3b0>
    0x237852f: add    rax,0x10
    0x2378533: mov    QWORD PTR [r15],rax
    0x2378536: lea    r14,[r15+0x88]
    0x237853d: mov    rdi,r14
    0x2378540: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2378545: lea    rbx,[r15+0x98]
    0x237854c: mov    rdi,rbx
    0x237854f: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2378554: mov    rdi,rbx
    0x2378557: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x237855c: mov    rdi,r14
    0x237855f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2378564: mov    rdi,r15
    0x2378567: pop    rbx
    0x2378568: pop    r14
    0x237856a: pop    r15
    0x237856c: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2378571: mov    rbx,rax
    0x2378574: lea    rdi,[r15+0x98]
    0x237857b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2378580: mov    rdi,r14
    0x2378583: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2378588: mov    rdi,r15
    0x237858b: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2378590: mov    rdi,rbx
    0x2378593: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x23785a0: push   rbx
    0x23785a1: mov    rbx,rdi
    0x23785a4: call   1e47900 <GameEffects::Requirements::DeclaredFriend::~DeclaredFriend()@plt>
    0x23785a9: mov    rdi,rbx
    0x23785ac: pop    rbx
    0x23785ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2378520);
}

} // namespace xp2::GameEffects::Requirements
