#include "xp2/GameEffects/Requirements/Denounced.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x2379020
void Denounced::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2379020: ret
    */
    xp2::unimplemented(0x2379020);
}

// XP2 pending 0x2379160
// XP2 pending 0x23791e0
Denounced::~Denounced() {
    /* XP2 assembly
    0x2379160: push   r15
    0x2379162: push   r14
    0x2379164: push   rbx
    0x2379165: mov    r15,rdi
    0x2379168: mov    rax,QWORD PTR [rip+0x17a3cb9]        # 3b1ce28 <vtable for GameEffects::Requirements::Denounced+0xf1da8>
    0x237916f: add    rax,0x10
    0x2379173: mov    QWORD PTR [r15],rax
    0x2379176: lea    r14,[r15+0x88]
    0x237917d: mov    rdi,r14
    0x2379180: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2379185: lea    rbx,[r15+0x98]
    0x237918c: mov    rdi,rbx
    0x237918f: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2379194: mov    rdi,rbx
    0x2379197: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x237919c: mov    rdi,r14
    0x237919f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23791a4: mov    rdi,r15
    0x23791a7: pop    rbx
    0x23791a8: pop    r14
    0x23791aa: pop    r15
    0x23791ac: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23791b1: mov    rbx,rax
    0x23791b4: lea    rdi,[r15+0x98]
    0x23791bb: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23791c0: mov    rdi,r14
    0x23791c3: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23791c8: mov    rdi,r15
    0x23791cb: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23791d0: mov    rdi,rbx
    0x23791d3: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x23791e0: push   rbx
    0x23791e1: mov    rbx,rdi
    0x23791e4: call   1e1e8d0 <GameEffects::Requirements::Denounced::~Denounced()@plt>
    0x23791e9: mov    rdi,rbx
    0x23791ec: pop    rbx
    0x23791ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2379160);
}

} // namespace xp2::GameEffects::Requirements
