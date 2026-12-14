#include "xp2/GameEffects/Requirements/AttackerPlotRequirement.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23744f0
// XP2 pending 0x2374920
AttackerPlotRequirement::~AttackerPlotRequirement() {
    /* XP2 assembly
    0x23744f0: push   r15
    0x23744f2: push   r14
    0x23744f4: push   rbx
    0x23744f5: mov    rbx,rdi
    0x23744f8: mov    rax,QWORD PTR [rip+0x17a8349]        # 3b1c848 <vtable for GameEffects::Requirements::AttackerPlotRequirement+0xf24d8>
    0x23744ff: add    rax,0x10
    0x2374503: mov    QWORD PTR [rbx],rax
    0x2374506: lea    r14,[rbx+0x88]
    0x237450d: mov    rdi,r14
    0x2374510: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2374515: mov    rdi,r14
    0x2374518: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x237451d: mov    rdi,rbx
    0x2374520: pop    rbx
    0x2374521: pop    r14
    0x2374523: pop    r15
    0x2374525: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x237452a: mov    r15,rax
    0x237452d: mov    rdi,r14
    0x2374530: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2374535: mov    rdi,rbx
    0x2374538: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x237453d: mov    rdi,r15
    0x2374540: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x2374920: ud2
    */
    xp2::unimplemented(0x23744f0);
}

} // namespace xp2::GameEffects::Requirements
