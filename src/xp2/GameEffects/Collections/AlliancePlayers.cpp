#include "xp2/GameEffects/Collections/AlliancePlayers.hpp"

namespace xp2::GameEffects::Collections {

// XP2 pending 0x2399eb0
// XP2 pending 0x2399f20
AlliancePlayers::~AlliancePlayers() {
    /* XP2 assembly
    0x2399eb0: push   r15
    0x2399eb2: push   r14
    0x2399eb4: push   rbx
    0x2399eb5: mov    r15,rdi
    0x2399eb8: mov    rax,QWORD PTR [rip+0x177e9c9]        # 3b18888 <vtable for GameEffects::Collections::AlliancePlayers+0xe7f58>
    0x2399ebf: add    rax,0x10
    0x2399ec3: mov    QWORD PTR [r15],rax
    0x2399ec6: lea    r14,[r15+0x68]
    0x2399eca: mov    rdi,r14
    0x2399ecd: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2399ed2: lea    rbx,[r15+0x58]
    0x2399ed6: mov    rdi,rbx
    0x2399ed9: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2399ede: mov    rdi,r14
    0x2399ee1: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2399ee6: mov    rdi,rbx
    0x2399ee9: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2399eee: mov    rdi,r15
    0x2399ef1: pop    rbx
    0x2399ef2: pop    r14
    0x2399ef4: pop    r15
    0x2399ef6: jmp    1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x2399efb: mov    rbx,rax
    0x2399efe: mov    rdi,r14
    0x2399f01: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2399f06: lea    rdi,[r15+0x58]
    0x2399f0a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2399f0f: mov    rdi,r15
    0x2399f12: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x2399f17: mov    rdi,rbx
    0x2399f1a: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x2399f20: push   rbx
    0x2399f21: mov    rbx,rdi
    0x2399f24: call   1f5fe80 <GameEffects::Collections::AlliancePlayers::~AlliancePlayers()@plt>
    0x2399f29: mov    rdi,rbx
    0x2399f2c: pop    rbx
    0x2399f2d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2399eb0);
}

// XP2 pending 0x2399f50
void AlliancePlayers::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2399f50: ret
    */
    xp2::unimplemented(0x2399f50);
}

// XP2 pending 0x25639f0
AlliancePlayers::AlliancePlayers() {
    /* XP2 assembly
    0x25639f0: push   r15
    0x25639f2: push   r14
    0x25639f4: push   rbx
    0x25639f5: mov    rbx,rdi
    0x25639f8: call   1ecd0e0 <GameEffects::Collections::SimpleCollection::SimpleCollection()@plt>
    0x25639fd: mov    rax,QWORD PTR [rip+0x15b4e84]        # 3b18888 <vtable for GameEffects::Collections::AlliancePlayers+0xe7f58>
    0x2563a04: add    rax,0x10
    0x2563a08: mov    QWORD PTR [rbx],rax
    0x2563a0b: lea    r14,[rbx+0x58]
    0x2563a0f: mov    rdi,r14
    0x2563a12: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2563a17: lea    rdi,[rbx+0x68]
    0x2563a1b: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2563a20: pop    rbx
    0x2563a21: pop    r14
    0x2563a23: pop    r15
    0x2563a25: ret
    0x2563a26: mov    r15,rax
    0x2563a29: mov    rdi,r14
    0x2563a2c: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2563a31: jmp    2563a36
    0x2563a33: mov    r15,rax
    0x2563a36: mov    rdi,rbx
    0x2563a39: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x2563a3e: mov    rdi,r15
    0x2563a41: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x25639f0);
}

} // namespace xp2::GameEffects::Collections
