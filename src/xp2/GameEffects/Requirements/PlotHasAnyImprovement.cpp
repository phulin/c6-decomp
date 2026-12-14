#include "xp2/GameEffects/Requirements/PlotHasAnyImprovement.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x238d280
void PlotHasAnyImprovement::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x238d280: ret
    */
    xp2::unimplemented(0x238d280);
}

// XP2 pending 0x238d4e0
// XP2 pending 0x238d5b0
PlotHasAnyImprovement::~PlotHasAnyImprovement() {
    /* XP2 assembly
    0x238d4e0: push   r15
    0x238d4e2: push   r14
    0x238d4e4: push   r13
    0x238d4e6: push   r12
    0x238d4e8: push   rbx
    0x238d4e9: mov    r13,rdi
    0x238d4ec: mov    rax,QWORD PTR [rip+0x178200d]        # 3b0f500 <vtable for GameEffects::Requirements::PlotHasAnyImprovement+0xe0ae0>
    0x238d4f3: add    rax,0x10
    0x238d4f7: mov    QWORD PTR [r13+0x0],rax
    0x238d4fb: lea    r14,[r13+0xa0]
    0x238d502: mov    rdi,r14
    0x238d505: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x238d50a: lea    r15,[r13+0xb0]
    0x238d511: mov    rdi,r15
    0x238d514: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x238d519: lea    r12,[r13+0xc0]
    0x238d520: mov    rdi,r12
    0x238d523: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x238d528: lea    rbx,[r13+0xd0]
    0x238d52f: mov    rdi,rbx
    0x238d532: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x238d537: mov    rdi,rbx
    0x238d53a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238d53f: mov    rdi,r12
    0x238d542: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238d547: mov    rdi,r15
    0x238d54a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238d54f: mov    rdi,r14
    0x238d552: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238d557: mov    rdi,r13
    0x238d55a: pop    rbx
    0x238d55b: pop    r12
    0x238d55d: pop    r13
    0x238d55f: pop    r14
    0x238d561: pop    r15
    0x238d563: jmp    1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x238d568: mov    rbx,rax
    0x238d56b: lea    rdi,[r13+0xd0]
    0x238d572: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238d577: lea    rdi,[r13+0xc0]
    0x238d57e: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238d583: lea    rdi,[r13+0xb0]
    0x238d58a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238d58f: mov    rdi,r14
    0x238d592: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238d597: mov    rdi,r13
    0x238d59a: call   1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x238d59f: mov    rdi,rbx
    0x238d5a2: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x238d5b0: push   rbx
    0x238d5b1: mov    rbx,rdi
    0x238d5b4: call   1e93450 <GameEffects::Requirements::PlotHasAnyImprovement::~PlotHasAnyImprovement()@plt>
    0x238d5b9: mov    rdi,rbx
    0x238d5bc: pop    rbx
    0x238d5bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x238d4e0);
}

} // namespace xp2::GameEffects::Requirements
