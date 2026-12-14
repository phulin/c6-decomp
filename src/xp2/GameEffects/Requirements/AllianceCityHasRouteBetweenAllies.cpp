#include "xp2/GameEffects/Requirements/AllianceCityHasRouteBetweenAllies.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23af9e0
void AllianceCityHasRouteBetweenAllies::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23af9e0: ret
    */
    xp2::unimplemented(0x23af9e0);
}

// XP2 pending 0x23afb30
// XP2 pending 0x23afbb0
AllianceCityHasRouteBetweenAllies::~AllianceCityHasRouteBetweenAllies() {
    /* XP2 assembly
    0x23afb30: push   r15
    0x23afb32: push   r14
    0x23afb34: push   rbx
    0x23afb35: mov    r15,rdi
    0x23afb38: mov    rax,QWORD PTR [rip+0x176e409]        # 3b1df48 <vtable for GameEffects::Requirements::AllianceCityHasRouteBetweenAllies+0xec808>
    0x23afb3f: add    rax,0x10
    0x23afb43: mov    QWORD PTR [r15],rax
    0x23afb46: lea    r14,[r15+0x88]
    0x23afb4d: mov    rdi,r14
    0x23afb50: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23afb55: lea    rbx,[r15+0x98]
    0x23afb5c: mov    rdi,rbx
    0x23afb5f: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23afb64: mov    rdi,rbx
    0x23afb67: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23afb6c: mov    rdi,r14
    0x23afb6f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23afb74: mov    rdi,r15
    0x23afb77: pop    rbx
    0x23afb78: pop    r14
    0x23afb7a: pop    r15
    0x23afb7c: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23afb81: mov    rbx,rax
    0x23afb84: lea    rdi,[r15+0x98]
    0x23afb8b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23afb90: mov    rdi,r14
    0x23afb93: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23afb98: mov    rdi,r15
    0x23afb9b: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23afba0: mov    rdi,rbx
    0x23afba3: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x23afbb0: push   rbx
    0x23afbb1: mov    rbx,rdi
    0x23afbb4: call   1e48500 <GameEffects::Requirements::AllianceCityHasRouteBetweenAllies::~AllianceCityHasRouteBetweenAllies()@plt>
    0x23afbb9: mov    rdi,rbx
    0x23afbbc: pop    rbx
    0x23afbbd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x23afb30);
}

} // namespace xp2::GameEffects::Requirements
