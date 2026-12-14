#include "xp2/GameEffects/Requirements/PlayerIsSharingInfo.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23bfe20
void PlayerIsSharingInfo::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23bfe20: ret
    */
    xp2::unimplemented(0x23bfe20);
}

// XP2 pending 0x23c0240
// XP2 pending 0x23c03b0
PlayerIsSharingInfo::~PlayerIsSharingInfo() {
    /* XP2 assembly
    0x23c0240: push   rbp
    0x23c0241: push   r15
    0x23c0243: push   r14
    0x23c0245: push   r13
    0x23c0247: push   r12
    0x23c0249: push   rbx
    0x23c024a: sub    rsp,0x18
    0x23c024e: mov    rbx,rdi
    0x23c0251: mov    rax,QWORD PTR [rip+0x175a4e0]        # 3b1a738 <vtable for GameEffects::Requirements::PlayerIsSharingInfo+0xe60d8>
    0x23c0258: add    rax,0x10
    0x23c025c: mov    QWORD PTR [rbx],rax
    0x23c025f: lea    rdi,[rbx+0x88]
    0x23c0266: mov    QWORD PTR [rsp],rdi
    0x23c026a: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c026f: lea    rdi,[rbx+0x98]
    0x23c0276: mov    QWORD PTR [rsp+0x10],rdi
    0x23c027b: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c0280: lea    rdi,[rbx+0xa8]
    0x23c0287: mov    QWORD PTR [rsp+0x8],rdi
    0x23c028c: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c0291: lea    r13,[rbx+0xb8]
    0x23c0298: mov    rdi,r13
    0x23c029b: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c02a0: lea    rbp,[rbx+0xc8]
    0x23c02a7: mov    rdi,rbp
    0x23c02aa: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c02af: lea    r14,[rbx+0xd8]
    0x23c02b6: mov    rdi,r14
    0x23c02b9: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c02be: lea    r15,[rbx+0xe8]
    0x23c02c5: mov    rdi,r15
    0x23c02c8: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c02cd: lea    r12,[rbx+0xf8]
    0x23c02d4: mov    rdi,r12
    0x23c02d7: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c02dc: mov    rdi,r12
    0x23c02df: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c02e4: mov    rdi,r15
    0x23c02e7: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c02ec: mov    rdi,r14
    0x23c02ef: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c02f4: mov    rdi,rbp
    0x23c02f7: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c02fc: mov    rdi,r13
    0x23c02ff: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c0304: mov    rdi,QWORD PTR [rsp+0x8]
    0x23c0309: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c030e: mov    rdi,QWORD PTR [rsp+0x10]
    0x23c0313: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c0318: mov    rdi,QWORD PTR [rsp]
    0x23c031c: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c0321: mov    rdi,rbx
    0x23c0324: add    rsp,0x18
    0x23c0328: pop    rbx
    0x23c0329: pop    r12
    0x23c032b: pop    r13
    0x23c032d: pop    r14
    0x23c032f: pop    r15
    0x23c0331: pop    rbp
    0x23c0332: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23c0337: mov    rbp,rax
    0x23c033a: lea    rdi,[rbx+0xf8]
    0x23c0341: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c0346: lea    rdi,[rbx+0xe8]
    0x23c034d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c0352: lea    rdi,[rbx+0xd8]
    0x23c0359: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c035e: lea    rdi,[rbx+0xc8]
    0x23c0365: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c036a: lea    rdi,[rbx+0xb8]
    0x23c0371: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c0376: lea    rdi,[rbx+0xa8]
    0x23c037d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c0382: lea    rdi,[rbx+0x98]
    0x23c0389: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c038e: mov    rdi,QWORD PTR [rsp]
    0x23c0392: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c0397: mov    rdi,rbx
    0x23c039a: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23c039f: mov    rdi,rbp
    0x23c03a2: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x23c03b0: push   rbx
    0x23c03b1: mov    rbx,rdi
    0x23c03b4: call   1f9e600 <GameEffects::Requirements::PlayerIsSharingInfo::~PlayerIsSharingInfo()@plt>
    0x23c03b9: mov    rdi,rbx
    0x23c03bc: pop    rbx
    0x23c03bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x23c0240);
}

} // namespace xp2::GameEffects::Requirements
