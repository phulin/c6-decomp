#include "xp2/GameEffects/Requirements/Delegation.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x2378a40
void Delegation::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2378a40: ret
    */
    xp2::unimplemented(0x2378a40);
}

// XP2 pending 0x2378b80
// XP2 pending 0x2378c00
Delegation::~Delegation() {
    /* XP2 assembly
    0x2378b80: push   r15
    0x2378b82: push   r14
    0x2378b84: push   rbx
    0x2378b85: mov    r15,rdi
    0x2378b88: mov    rax,QWORD PTR [rip+0x17994c1]        # 3b12050 <vtable for GameEffects::Requirements::Delegation+0xe7170>
    0x2378b8f: add    rax,0x10
    0x2378b93: mov    QWORD PTR [r15],rax
    0x2378b96: lea    r14,[r15+0x88]
    0x2378b9d: mov    rdi,r14
    0x2378ba0: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2378ba5: lea    rbx,[r15+0x98]
    0x2378bac: mov    rdi,rbx
    0x2378baf: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2378bb4: mov    rdi,rbx
    0x2378bb7: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2378bbc: mov    rdi,r14
    0x2378bbf: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2378bc4: mov    rdi,r15
    0x2378bc7: pop    rbx
    0x2378bc8: pop    r14
    0x2378bca: pop    r15
    0x2378bcc: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2378bd1: mov    rbx,rax
    0x2378bd4: lea    rdi,[r15+0x98]
    0x2378bdb: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2378be0: mov    rdi,r14
    0x2378be3: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2378be8: mov    rdi,r15
    0x2378beb: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2378bf0: mov    rdi,rbx
    0x2378bf3: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x2378c00: push   rbx
    0x2378c01: mov    rbx,rdi
    0x2378c04: call   1e0d870 <GameEffects::Requirements::Delegation::~Delegation()@plt>
    0x2378c09: mov    rdi,rbx
    0x2378c0c: pop    rbx
    0x2378c0d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2378b80);
}

} // namespace xp2::GameEffects::Requirements
