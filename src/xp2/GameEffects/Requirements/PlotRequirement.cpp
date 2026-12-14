#include "xp2/GameEffects/Requirements/PlotRequirement.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x238f0b0
// XP2 pending 0x23f8b20
PlotRequirement::~PlotRequirement() {
    /* XP2 assembly
    0x238f0b0: ud2
    */
    /* XP2 assembly
    0x23f8b20: push   r15
    0x23f8b22: push   r14
    0x23f8b24: push   rbx
    0x23f8b25: mov    rbx,rdi
    0x23f8b28: mov    rax,QWORD PTR [rip+0x1724321]        # 3b1ce50 <vtable for GameEffects::Requirements::PlotRequirement+0xede40>
    0x23f8b2f: add    rax,0x10
    0x23f8b33: mov    QWORD PTR [rbx],rax
    0x23f8b36: lea    r14,[rbx+0x90]
    0x23f8b3d: mov    rdi,r14
    0x23f8b40: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23f8b45: mov    rdi,r14
    0x23f8b48: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23f8b4d: mov    rdi,rbx
    0x23f8b50: pop    rbx
    0x23f8b51: pop    r14
    0x23f8b53: pop    r15
    0x23f8b55: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23f8b5a: mov    r15,rax
    0x23f8b5d: mov    rdi,r14
    0x23f8b60: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23f8b65: mov    rdi,rbx
    0x23f8b68: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23f8b6d: mov    rdi,r15
    0x23f8b70: call   1fcd1f0 <__clang_call_terminate>
    */
    xp2::unimplemented(0x238f0b0);
}

} // namespace xp2::GameEffects::Requirements
