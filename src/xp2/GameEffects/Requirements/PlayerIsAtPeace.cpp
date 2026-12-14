#include "xp2/GameEffects/Requirements/PlayerIsAtPeace.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23be650
const char * PlayerIsAtPeace::GetTypeName() {
    /* XP2 assembly
    0x23be650: lea    rax,[rip+0xa55b96]        # 2e141ed <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x273d>
    0x23be657: ret
    */
    xp2::unimplemented(0x23be650);
}

// XP2 pending 0x23be660
void PlayerIsAtPeace::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23be660: ret
    */
    xp2::unimplemented(0x23be660);
}

// XP2 pending 0x23be940
// XP2 pending 0x23bea10
PlayerIsAtPeace::~PlayerIsAtPeace() {
    /* XP2 assembly
    0x23be940: push   r15
    0x23be942: push   r14
    0x23be944: push   r13
    0x23be946: push   r12
    0x23be948: push   rbx
    0x23be949: mov    r13,rdi
    0x23be94c: mov    rax,QWORD PTR [rip+0x175d555]        # 3b1bea8 <vtable for GameEffects::Requirements::PlayerIsAtPeace+0xe7d28>
    0x23be953: add    rax,0x10
    0x23be957: mov    QWORD PTR [r13+0x0],rax
    0x23be95b: lea    r14,[r13+0x90]
    0x23be962: mov    rdi,r14
    0x23be965: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23be96a: lea    r15,[r13+0xa0]
    0x23be971: mov    rdi,r15
    0x23be974: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23be979: lea    r12,[r13+0xb0]
    0x23be980: mov    rdi,r12
    0x23be983: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23be988: lea    rbx,[r13+0xc0]
    0x23be98f: mov    rdi,rbx
    0x23be992: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23be997: mov    rdi,rbx
    0x23be99a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23be99f: mov    rdi,r12
    0x23be9a2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23be9a7: mov    rdi,r15
    0x23be9aa: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23be9af: mov    rdi,r14
    0x23be9b2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23be9b7: mov    rdi,r13
    0x23be9ba: pop    rbx
    0x23be9bb: pop    r12
    0x23be9bd: pop    r13
    0x23be9bf: pop    r14
    0x23be9c1: pop    r15
    0x23be9c3: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23be9c8: mov    rbx,rax
    0x23be9cb: lea    rdi,[r13+0xc0]
    0x23be9d2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23be9d7: lea    rdi,[r13+0xb0]
    0x23be9de: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23be9e3: lea    rdi,[r13+0xa0]
    0x23be9ea: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23be9ef: mov    rdi,r14
    0x23be9f2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23be9f7: mov    rdi,r13
    0x23be9fa: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23be9ff: mov    rdi,rbx
    0x23bea02: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x23bea10: push   rbx
    0x23bea11: mov    rbx,rdi
    0x23bea14: call   1f793a0 <GameEffects::Requirements::PlayerIsAtPeace::~PlayerIsAtPeace()@plt>
    0x23bea19: mov    rdi,rbx
    0x23bea1c: pop    rbx
    0x23bea1d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x23be940);
}

} // namespace xp2::GameEffects::Requirements
