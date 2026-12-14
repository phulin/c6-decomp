#include "xp2/GameEffects/Requirements/PlotAdjacentImprovementTypeMatches.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x238b5a0
void PlotAdjacentImprovementTypeMatches::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x238b5a0: ret
    */
    xp2::unimplemented(0x238b5a0);
}

// XP2 pending 0x238b830
// XP2 pending 0x238b900
PlotAdjacentImprovementTypeMatches::~PlotAdjacentImprovementTypeMatches() {
    /* XP2 assembly
    0x238b830: push   r15
    0x238b832: push   r14
    0x238b834: push   r13
    0x238b836: push   r12
    0x238b838: push   rbx
    0x238b839: mov    r13,rdi
    0x238b83c: mov    rax,QWORD PTR [rip+0x1786605]        # 3b11e48 <vtable for GameEffects::Requirements::PlotAdjacentImprovementTypeMatches+0xe3a58>
    0x238b843: add    rax,0x10
    0x238b847: mov    QWORD PTR [r13+0x0],rax
    0x238b84b: lea    r14,[r13+0xa8]
    0x238b852: mov    rdi,r14
    0x238b855: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x238b85a: lea    r15,[r13+0xb8]
    0x238b861: mov    rdi,r15
    0x238b864: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x238b869: lea    r12,[r13+0xc8]
    0x238b870: mov    rdi,r12
    0x238b873: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x238b878: lea    rbx,[r13+0xd8]
    0x238b87f: mov    rdi,rbx
    0x238b882: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x238b887: mov    rdi,rbx
    0x238b88a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238b88f: mov    rdi,r12
    0x238b892: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238b897: mov    rdi,r15
    0x238b89a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238b89f: mov    rdi,r14
    0x238b8a2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238b8a7: mov    rdi,r13
    0x238b8aa: pop    rbx
    0x238b8ab: pop    r12
    0x238b8ad: pop    r13
    0x238b8af: pop    r14
    0x238b8b1: pop    r15
    0x238b8b3: jmp    1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x238b8b8: mov    rbx,rax
    0x238b8bb: lea    rdi,[r13+0xd8]
    0x238b8c2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238b8c7: lea    rdi,[r13+0xc8]
    0x238b8ce: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238b8d3: lea    rdi,[r13+0xb8]
    0x238b8da: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238b8df: mov    rdi,r14
    0x238b8e2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238b8e7: mov    rdi,r13
    0x238b8ea: call   1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x238b8ef: mov    rdi,rbx
    0x238b8f2: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x238b900: push   rbx
    0x238b901: mov    rbx,rdi
    0x238b904: call   1e3df50 <GameEffects::Requirements::PlotAdjacentImprovementTypeMatches::~PlotAdjacentImprovementTypeMatches()@plt>
    0x238b909: mov    rdi,rbx
    0x238b90c: pop    rbx
    0x238b90d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x238b830);
}

} // namespace xp2::GameEffects::Requirements
