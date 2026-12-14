#include "xp2/GameEffects/Collections/EmergencyCities.hpp"

namespace xp2::GameEffects::Collections {

// XP2 pending 0x239bc40
// XP2 pending 0x239bcb0
EmergencyCities::~EmergencyCities() {
    /* XP2 assembly
    0x239bc40: push   r15
    0x239bc42: push   r14
    0x239bc44: push   rbx
    0x239bc45: mov    r15,rdi
    0x239bc48: mov    rax,QWORD PTR [rip+0x1775b99]        # 3b117e8 <vtable for GameEffects::Collections::EmergencyCities+0xe0ac8>
    0x239bc4f: add    rax,0x10
    0x239bc53: mov    QWORD PTR [r15],rax
    0x239bc56: lea    r14,[r15+0x58]
    0x239bc5a: mov    rdi,r14
    0x239bc5d: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x239bc62: lea    rbx,[r15+0x68]
    0x239bc66: mov    rdi,rbx
    0x239bc69: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x239bc6e: mov    rdi,rbx
    0x239bc71: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239bc76: mov    rdi,r14
    0x239bc79: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239bc7e: mov    rdi,r15
    0x239bc81: pop    rbx
    0x239bc82: pop    r14
    0x239bc84: pop    r15
    0x239bc86: jmp    1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x239bc8b: mov    rbx,rax
    0x239bc8e: lea    rdi,[r15+0x68]
    0x239bc92: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239bc97: mov    rdi,r14
    0x239bc9a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239bc9f: mov    rdi,r15
    0x239bca2: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x239bca7: mov    rdi,rbx
    0x239bcaa: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x239bcb0: push   rbx
    0x239bcb1: mov    rbx,rdi
    0x239bcb4: call   1ed3b70 <GameEffects::Collections::EmergencyCities::~EmergencyCities()@plt>
    0x239bcb9: mov    rdi,rbx
    0x239bcbc: pop    rbx
    0x239bcbd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x239bc40);
}

// XP2 pending 0x239bce0
void EmergencyCities::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x239bce0: ret
    */
    xp2::unimplemented(0x239bce0);
}

// XP2 pending 0x2567b00
EmergencyCities::EmergencyCities() {
    /* XP2 assembly
    0x2567b00: push   r15
    0x2567b02: push   r14
    0x2567b04: push   rbx
    0x2567b05: mov    rbx,rdi
    0x2567b08: call   1ecd0e0 <GameEffects::Collections::SimpleCollection::SimpleCollection()@plt>
    0x2567b0d: mov    rax,QWORD PTR [rip+0x15a9cd4]        # 3b117e8 <vtable for GameEffects::Collections::EmergencyCities+0xe0ac8>
    0x2567b14: add    rax,0x10
    0x2567b18: mov    QWORD PTR [rbx],rax
    0x2567b1b: lea    r14,[rbx+0x58]
    0x2567b1f: mov    rdi,r14
    0x2567b22: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2567b27: lea    rdi,[rbx+0x68]
    0x2567b2b: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2567b30: pop    rbx
    0x2567b31: pop    r14
    0x2567b33: pop    r15
    0x2567b35: ret
    0x2567b36: mov    r15,rax
    0x2567b39: mov    rdi,r14
    0x2567b3c: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2567b41: jmp    2567b46
    0x2567b43: mov    r15,rax
    0x2567b46: mov    rdi,rbx
    0x2567b49: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x2567b4e: mov    rdi,r15
    0x2567b51: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2567b00);
}

} // namespace xp2::GameEffects::Collections
