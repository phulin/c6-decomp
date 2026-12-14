#include "xp2/GameEffects/Requirements/PlotAdjacentToOwner.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x238bde0
void PlotAdjacentToOwner::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x238bde0: ret
    */
    xp2::unimplemented(0x238bde0);
}

// XP2 pending 0x238c130
// XP2 pending 0x238c1b0
PlotAdjacentToOwner::~PlotAdjacentToOwner() {
    /* XP2 assembly
    0x238c130: push   r15
    0x238c132: push   r14
    0x238c134: push   rbx
    0x238c135: mov    r15,rdi
    0x238c138: mov    rax,QWORD PTR [rip+0x17901a1]        # 3b1c2e0 <vtable for GameEffects::Requirements::PlotAdjacentToOwner+0xedd10>
    0x238c13f: add    rax,0x10
    0x238c143: mov    QWORD PTR [r15],rax
    0x238c146: lea    r14,[r15+0x90]
    0x238c14d: mov    rdi,r14
    0x238c150: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x238c155: lea    rbx,[r15+0xa0]
    0x238c15c: mov    rdi,rbx
    0x238c15f: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x238c164: mov    rdi,rbx
    0x238c167: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238c16c: mov    rdi,r14
    0x238c16f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238c174: mov    rdi,r15
    0x238c177: pop    rbx
    0x238c178: pop    r14
    0x238c17a: pop    r15
    0x238c17c: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x238c181: mov    rbx,rax
    0x238c184: lea    rdi,[r15+0xa0]
    0x238c18b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238c190: mov    rdi,r14
    0x238c193: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238c198: mov    rdi,r15
    0x238c19b: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x238c1a0: mov    rdi,rbx
    0x238c1a3: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x238c1b0: push   rbx
    0x238c1b1: mov    rbx,rdi
    0x238c1b4: call   1eeecf0 <GameEffects::Requirements::PlotAdjacentToOwner::~PlotAdjacentToOwner()@plt>
    0x238c1b9: mov    rdi,rbx
    0x238c1bc: pop    rbx
    0x238c1bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x238c130);
}

} // namespace xp2::GameEffects::Requirements
