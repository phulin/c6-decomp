#include "xp2/GameEffects/Collections/PlayerUnits.hpp"

namespace xp2::GameEffects::Collections {

// XP2 pending 0x2341fc0
// XP2 pending 0x2342030
PlayerUnits::~PlayerUnits() {
    /* XP2 assembly
    0x2341fc0: push   r15
    0x2341fc2: push   r14
    0x2341fc4: push   rbx
    0x2341fc5: mov    r15,rdi
    0x2341fc8: mov    rax,QWORD PTR [rip+0x17d0f79]        # 3b12f48 <vtable for GameEffects::Collections::PlayerUnits+0xe9900>
    0x2341fcf: add    rax,0x10
    0x2341fd3: mov    QWORD PTR [r15],rax
    0x2341fd6: lea    r14,[r15+0x58]
    0x2341fda: mov    rdi,r14
    0x2341fdd: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2341fe2: lea    rbx,[r15+0x68]
    0x2341fe6: mov    rdi,rbx
    0x2341fe9: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2341fee: mov    rdi,rbx
    0x2341ff1: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2341ff6: mov    rdi,r14
    0x2341ff9: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2341ffe: mov    rdi,r15
    0x2342001: pop    rbx
    0x2342002: pop    r14
    0x2342004: pop    r15
    0x2342006: jmp    1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x234200b: mov    rbx,rax
    0x234200e: lea    rdi,[r15+0x68]
    0x2342012: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2342017: mov    rdi,r14
    0x234201a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x234201f: mov    rdi,r15
    0x2342022: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x2342027: mov    rdi,rbx
    0x234202a: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x2342030: push   rbx
    0x2342031: mov    rbx,rdi
    0x2342034: call   1e2b3e0 <GameEffects::Collections::PlayerUnits::~PlayerUnits()@plt>
    0x2342039: mov    rdi,rbx
    0x234203c: pop    rbx
    0x234203d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2341fc0);
}

// XP2 pending 0x2342060
void PlayerUnits::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2342060: ret
    */
    xp2::unimplemented(0x2342060);
}

// XP2 pending 0x2464970
PlayerUnits::PlayerUnits() {
    /* XP2 assembly
    0x2464970: push   r15
    0x2464972: push   r14
    0x2464974: push   rbx
    0x2464975: mov    rbx,rdi
    0x2464978: call   1ecd0e0 <GameEffects::Collections::SimpleCollection::SimpleCollection()@plt>
    0x246497d: mov    rax,QWORD PTR [rip+0x16ae5c4]        # 3b12f48 <vtable for GameEffects::Collections::PlayerUnits+0xe9900>
    0x2464984: add    rax,0x10
    0x2464988: mov    QWORD PTR [rbx],rax
    0x246498b: lea    r14,[rbx+0x58]
    0x246498f: mov    rdi,r14
    0x2464992: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2464997: lea    rdi,[rbx+0x68]
    0x246499b: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x24649a0: pop    rbx
    0x24649a1: pop    r14
    0x24649a3: pop    r15
    0x24649a5: ret
    0x24649a6: mov    r15,rax
    0x24649a9: mov    rdi,r14
    0x24649ac: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x24649b1: jmp    24649b6
    0x24649b3: mov    r15,rax
    0x24649b6: mov    rdi,rbx
    0x24649b9: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x24649be: mov    rdi,r15
    0x24649c1: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2464970);
}

} // namespace xp2::GameEffects::Collections
