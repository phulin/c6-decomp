#include "xp2/GameEffects/Collections/MajorPlayers.hpp"

namespace xp2::GameEffects::Collections {

// XP2 pending 0x23404c0
// XP2 pending 0x2340560
MajorPlayers::~MajorPlayers() {
    /* XP2 assembly
    0x23404c0: push   r15
    0x23404c2: push   r14
    0x23404c4: push   r12
    0x23404c6: push   rbx
    0x23404c7: push   rax
    0x23404c8: mov    r12,rdi
    0x23404cb: mov    rax,QWORD PTR [rip+0x17df7d6]        # 3b1fca8 <vtable for GameEffects::Collections::MajorPlayers+0xf69c0>
    0x23404d2: add    rax,0x10
    0x23404d6: mov    QWORD PTR [r12],rax
    0x23404da: lea    r14,[r12+0x68]
    0x23404df: mov    rdi,r14
    0x23404e2: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23404e7: lea    r15,[r12+0x58]
    0x23404ec: mov    rdi,r15
    0x23404ef: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23404f4: lea    rbx,[r12+0x78]
    0x23404f9: mov    rdi,rbx
    0x23404fc: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2340501: mov    rdi,rbx
    0x2340504: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2340509: mov    rdi,r14
    0x234050c: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2340511: mov    rdi,r15
    0x2340514: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2340519: mov    rdi,r12
    0x234051c: add    rsp,0x8
    0x2340520: pop    rbx
    0x2340521: pop    r12
    0x2340523: pop    r14
    0x2340525: pop    r15
    0x2340527: jmp    1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x234052c: mov    rbx,rax
    0x234052f: lea    rdi,[r12+0x78]
    0x2340534: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2340539: mov    rdi,r14
    0x234053c: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2340541: lea    rdi,[r12+0x58]
    0x2340546: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x234054b: mov    rdi,r12
    0x234054e: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x2340553: mov    rdi,rbx
    0x2340556: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x2340560: push   rbx
    0x2340561: mov    rbx,rdi
    0x2340564: call   1e72b40 <GameEffects::Collections::MajorPlayers::~MajorPlayers()@plt>
    0x2340569: mov    rdi,rbx
    0x234056c: pop    rbx
    0x234056d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x23404c0);
}

// XP2 pending 0x2340590
void MajorPlayers::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2340590: ret
    */
    xp2::unimplemented(0x2340590);
}

// XP2 pending 0x245f410
MajorPlayers::MajorPlayers() {
    /* XP2 assembly
    0x245f410: push   r15
    0x245f412: push   r14
    0x245f414: push   r12
    0x245f416: push   rbx
    0x245f417: push   rax
    0x245f418: mov    rbx,rdi
    0x245f41b: call   1ecd0e0 <GameEffects::Collections::SimpleCollection::SimpleCollection()@plt>
    0x245f420: mov    rax,QWORD PTR [rip+0x16c0881]        # 3b1fca8 <vtable for GameEffects::Collections::MajorPlayers+0xf69c0>
    0x245f427: add    rax,0x10
    0x245f42b: mov    QWORD PTR [rbx],rax
    0x245f42e: lea    r14,[rbx+0x58]
    0x245f432: mov    rdi,r14
    0x245f435: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x245f43a: lea    r12,[rbx+0x68]
    0x245f43e: mov    rdi,r12
    0x245f441: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x245f446: lea    rdi,[rbx+0x78]
    0x245f44a: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x245f44f: add    rsp,0x8
    0x245f453: pop    rbx
    0x245f454: pop    r12
    0x245f456: pop    r14
    0x245f458: pop    r15
    0x245f45a: ret
    0x245f45b: mov    r15,rax
    0x245f45e: mov    rdi,r12
    0x245f461: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x245f466: jmp    245f46b
    0x245f468: mov    r15,rax
    0x245f46b: mov    rdi,r14
    0x245f46e: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x245f473: jmp    245f478
    0x245f475: mov    r15,rax
    0x245f478: mov    rdi,rbx
    0x245f47b: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x245f480: mov    rdi,r15
    0x245f483: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x245f410);
}

} // namespace xp2::GameEffects::Collections
