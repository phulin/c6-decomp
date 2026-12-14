#include "xp2/GameEffects/Requirements/PlotUnitEmbarked.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23c8db0
void PlotUnitEmbarked::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23c8db0: ret
    */
    xp2::unimplemented(0x23c8db0);
}

// XP2 pending 0x23c8e70
// XP2 pending 0x23c8ed0
PlotUnitEmbarked::~PlotUnitEmbarked() {
    /* XP2 assembly
    0x23c8e70: push   r15
    0x23c8e72: push   r14
    0x23c8e74: push   rbx
    0x23c8e75: mov    rbx,rdi
    0x23c8e78: mov    rax,QWORD PTR [rip+0x1758c79]        # 3b21af8 <vtable for GameEffects::Requirements::PlotUnitEmbarked+0xebdb8>
    0x23c8e7f: add    rax,0x10
    0x23c8e83: mov    QWORD PTR [rbx],rax
    0x23c8e86: lea    r14,[rbx+0xa0]
    0x23c8e8d: mov    rdi,r14
    0x23c8e90: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c8e95: mov    rdi,r14
    0x23c8e98: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c8e9d: mov    rdi,rbx
    0x23c8ea0: pop    rbx
    0x23c8ea1: pop    r14
    0x23c8ea3: pop    r15
    0x23c8ea5: jmp    1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x23c8eaa: mov    r15,rax
    0x23c8ead: mov    rdi,r14
    0x23c8eb0: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c8eb5: mov    rdi,rbx
    0x23c8eb8: call   1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x23c8ebd: mov    rdi,r15
    0x23c8ec0: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x23c8ed0: push   rbx
    0x23c8ed1: mov    rbx,rdi
    0x23c8ed4: call   1e5fe20 <GameEffects::Requirements::PlotUnitEmbarked::~PlotUnitEmbarked()@plt>
    0x23c8ed9: mov    rdi,rbx
    0x23c8edc: pop    rbx
    0x23c8edd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x23c8e70);
}

} // namespace xp2::GameEffects::Requirements
