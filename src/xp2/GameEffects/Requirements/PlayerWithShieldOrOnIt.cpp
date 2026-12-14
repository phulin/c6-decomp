#include "xp2/GameEffects/Requirements/PlayerWithShieldOrOnIt.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23895d0
void PlayerWithShieldOrOnIt::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23895d0: ret
    */
    xp2::unimplemented(0x23895d0);
}

// XP2 pending 0x23897a0
// XP2 pending 0x2389820
PlayerWithShieldOrOnIt::~PlayerWithShieldOrOnIt() {
    /* XP2 assembly
    0x23897a0: push   r15
    0x23897a2: push   r14
    0x23897a4: push   rbx
    0x23897a5: mov    r15,rdi
    0x23897a8: mov    rax,QWORD PTR [rip+0x1789109]        # 3b128b8 <vtable for GameEffects::Requirements::PlayerWithShieldOrOnIt+0xe49e8>
    0x23897af: add    rax,0x10
    0x23897b3: mov    QWORD PTR [r15],rax
    0x23897b6: lea    r14,[r15+0x90]
    0x23897bd: mov    rdi,r14
    0x23897c0: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23897c5: lea    rbx,[r15+0xa0]
    0x23897cc: mov    rdi,rbx
    0x23897cf: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23897d4: mov    rdi,rbx
    0x23897d7: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23897dc: mov    rdi,r14
    0x23897df: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23897e4: mov    rdi,r15
    0x23897e7: pop    rbx
    0x23897e8: pop    r14
    0x23897ea: pop    r15
    0x23897ec: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23897f1: mov    rbx,rax
    0x23897f4: lea    rdi,[r15+0xa0]
    0x23897fb: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2389800: mov    rdi,r14
    0x2389803: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2389808: mov    rdi,r15
    0x238980b: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2389810: mov    rdi,rbx
    0x2389813: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x2389820: push   rbx
    0x2389821: mov    rbx,rdi
    0x2389824: call   1f14de0 <GameEffects::Requirements::PlayerWithShieldOrOnIt::~PlayerWithShieldOrOnIt()@plt>
    0x2389829: mov    rdi,rbx
    0x238982c: pop    rbx
    0x238982d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x23897a0);
}

} // namespace xp2::GameEffects::Requirements
