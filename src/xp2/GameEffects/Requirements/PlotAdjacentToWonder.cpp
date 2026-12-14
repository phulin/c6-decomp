#include "xp2/GameEffects/Requirements/PlotAdjacentToWonder.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x238c360
void PlotAdjacentToWonder::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x238c360: ret
    */
    xp2::unimplemented(0x238c360);
}

// XP2 pending 0x238c540
// XP2 pending 0x238c5f0
PlotAdjacentToWonder::~PlotAdjacentToWonder() {
    /* XP2 assembly
    0x238c540: push   r15
    0x238c542: push   r14
    0x238c544: push   r12
    0x238c546: push   rbx
    0x238c547: push   rax
    0x238c548: mov    r12,rdi
    0x238c54b: mov    rax,QWORD PTR [rip+0x17955c6]        # 3b21b18 <vtable for GameEffects::Requirements::PlotAdjacentToWonder+0xf3478>
    0x238c552: add    rax,0x10
    0x238c556: mov    QWORD PTR [r12],rax
    0x238c55a: lea    r14,[r12+0xa8]
    0x238c562: mov    rdi,r14
    0x238c565: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x238c56a: lea    r15,[r12+0xb8]
    0x238c572: mov    rdi,r15
    0x238c575: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x238c57a: lea    rbx,[r12+0xc8]
    0x238c582: mov    rdi,rbx
    0x238c585: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x238c58a: mov    rdi,rbx
    0x238c58d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238c592: mov    rdi,r15
    0x238c595: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238c59a: mov    rdi,r14
    0x238c59d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238c5a2: mov    rdi,r12
    0x238c5a5: add    rsp,0x8
    0x238c5a9: pop    rbx
    0x238c5aa: pop    r12
    0x238c5ac: pop    r14
    0x238c5ae: pop    r15
    0x238c5b0: jmp    1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x238c5b5: mov    rbx,rax
    0x238c5b8: lea    rdi,[r12+0xc8]
    0x238c5c0: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238c5c5: lea    rdi,[r12+0xb8]
    0x238c5cd: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238c5d2: mov    rdi,r14
    0x238c5d5: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238c5da: mov    rdi,r12
    0x238c5dd: call   1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x238c5e2: mov    rdi,rbx
    0x238c5e5: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x238c5f0: push   rbx
    0x238c5f1: mov    rbx,rdi
    0x238c5f4: call   1f2ccd0 <GameEffects::Requirements::PlotAdjacentToWonder::~PlotAdjacentToWonder()@plt>
    0x238c5f9: mov    rdi,rbx
    0x238c5fc: pop    rbx
    0x238c5fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x238c540);
}

} // namespace xp2::GameEffects::Requirements
