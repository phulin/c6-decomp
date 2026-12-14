#include "xp2/GameEffects/Requirements/PlotImprovementTypeMatches.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x238ddd0
void PlotImprovementTypeMatches::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x238ddd0: ret
    */
    xp2::unimplemented(0x238ddd0);
}

// XP2 pending 0x238e1c0
// XP2 pending 0x238e2b0
PlotImprovementTypeMatches::~PlotImprovementTypeMatches() {
    /* XP2 assembly
    0x238e1c0: push   rbp
    0x238e1c1: push   r15
    0x238e1c3: push   r14
    0x238e1c5: push   r13
    0x238e1c7: push   r12
    0x238e1c9: push   rbx
    0x238e1ca: push   rax
    0x238e1cb: mov    rbx,rdi
    0x238e1ce: mov    rax,QWORD PTR [rip+0x17850d3]        # 3b132a8 <vtable for GameEffects::Requirements::PlotImprovementTypeMatches+0xe45f8>
    0x238e1d5: add    rax,0x10
    0x238e1d9: mov    QWORD PTR [rbx],rax
    0x238e1dc: lea    r14,[rbx+0xa0]
    0x238e1e3: mov    rdi,r14
    0x238e1e6: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x238e1eb: lea    r15,[rbx+0xb0]
    0x238e1f2: mov    rdi,r15
    0x238e1f5: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x238e1fa: lea    r12,[rbx+0xc0]
    0x238e201: mov    rdi,r12
    0x238e204: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x238e209: lea    rbp,[rbx+0xd0]
    0x238e210: mov    rdi,rbp
    0x238e213: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x238e218: lea    r13,[rbx+0x90]
    0x238e21f: mov    rdi,r13
    0x238e222: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x238e227: mov    rdi,rbp
    0x238e22a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238e22f: mov    rdi,r12
    0x238e232: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238e237: mov    rdi,r15
    0x238e23a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238e23f: mov    rdi,r14
    0x238e242: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238e247: mov    rdi,r13
    0x238e24a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238e24f: mov    rdi,rbx
    0x238e252: add    rsp,0x8
    0x238e256: pop    rbx
    0x238e257: pop    r12
    0x238e259: pop    r13
    0x238e25b: pop    r14
    0x238e25d: pop    r15
    0x238e25f: pop    rbp
    0x238e260: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x238e265: mov    rbp,rax
    0x238e268: lea    rdi,[rbx+0xd0]
    0x238e26f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238e274: lea    rdi,[rbx+0xc0]
    0x238e27b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238e280: lea    rdi,[rbx+0xb0]
    0x238e287: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238e28c: mov    rdi,r14
    0x238e28f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238e294: lea    rdi,[rbx+0x90]
    0x238e29b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238e2a0: mov    rdi,rbx
    0x238e2a3: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x238e2a8: mov    rdi,rbp
    0x238e2ab: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x238e2b0: push   rbx
    0x238e2b1: mov    rbx,rdi
    0x238e2b4: call   1f7be30 <GameEffects::Requirements::PlotImprovementTypeMatches::~PlotImprovementTypeMatches()@plt>
    0x238e2b9: mov    rdi,rbx
    0x238e2bc: pop    rbx
    0x238e2bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x238e1c0);
}

} // namespace xp2::GameEffects::Requirements
