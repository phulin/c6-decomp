#include "xp2/GameEffects/Collections/PlayerCapitalCity.hpp"

namespace xp2::GameEffects::Collections {

// XP2 pending 0x2340f60
// XP2 pending 0x2340fd0
PlayerCapitalCity::~PlayerCapitalCity() {
    /* XP2 assembly
    0x2340f60: push   r15
    0x2340f62: push   r14
    0x2340f64: push   rbx
    0x2340f65: mov    r15,rdi
    0x2340f68: mov    rax,QWORD PTR [rip+0x17ce231]        # 3b0f1a0 <vtable for GameEffects::Collections::PlayerCapitalCity+0xe5d98>
    0x2340f6f: add    rax,0x10
    0x2340f73: mov    QWORD PTR [r15],rax
    0x2340f76: lea    r14,[r15+0x58]
    0x2340f7a: mov    rdi,r14
    0x2340f7d: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2340f82: lea    rbx,[r15+0x68]
    0x2340f86: mov    rdi,rbx
    0x2340f89: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2340f8e: mov    rdi,rbx
    0x2340f91: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2340f96: mov    rdi,r14
    0x2340f99: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2340f9e: mov    rdi,r15
    0x2340fa1: pop    rbx
    0x2340fa2: pop    r14
    0x2340fa4: pop    r15
    0x2340fa6: jmp    1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x2340fab: mov    rbx,rax
    0x2340fae: lea    rdi,[r15+0x68]
    0x2340fb2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2340fb7: mov    rdi,r14
    0x2340fba: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2340fbf: mov    rdi,r15
    0x2340fc2: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x2340fc7: mov    rdi,rbx
    0x2340fca: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x2340fd0: push   rbx
    0x2340fd1: mov    rbx,rdi
    0x2340fd4: call   1e55500 <GameEffects::Collections::PlayerCapitalCity::~PlayerCapitalCity()@plt>
    0x2340fd9: mov    rdi,rbx
    0x2340fdc: pop    rbx
    0x2340fdd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2340f60);
}

// XP2 pending 0x2341000
void PlayerCapitalCity::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2341000: ret
    */
    xp2::unimplemented(0x2341000);
}

// XP2 pending 0x2461fb0
PlayerCapitalCity::PlayerCapitalCity() {
    /* XP2 assembly
    0x2461fb0: push   r15
    0x2461fb2: push   r14
    0x2461fb4: push   rbx
    0x2461fb5: mov    rbx,rdi
    0x2461fb8: call   1ecd0e0 <GameEffects::Collections::SimpleCollection::SimpleCollection()@plt>
    0x2461fbd: mov    rax,QWORD PTR [rip+0x16ad1dc]        # 3b0f1a0 <vtable for GameEffects::Collections::PlayerCapitalCity+0xe5d98>
    0x2461fc4: add    rax,0x10
    0x2461fc8: mov    QWORD PTR [rbx],rax
    0x2461fcb: lea    r14,[rbx+0x58]
    0x2461fcf: mov    rdi,r14
    0x2461fd2: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2461fd7: lea    rdi,[rbx+0x68]
    0x2461fdb: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2461fe0: pop    rbx
    0x2461fe1: pop    r14
    0x2461fe3: pop    r15
    0x2461fe5: ret
    0x2461fe6: mov    r15,rax
    0x2461fe9: mov    rdi,r14
    0x2461fec: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2461ff1: jmp    2461ff6
    0x2461ff3: mov    r15,rax
    0x2461ff6: mov    rdi,rbx
    0x2461ff9: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x2461ffe: mov    rdi,r15
    0x2462001: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2461fb0);
}

} // namespace xp2::GameEffects::Collections
