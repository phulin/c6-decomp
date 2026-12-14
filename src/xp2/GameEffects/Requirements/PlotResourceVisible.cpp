#include "xp2/GameEffects/Requirements/PlotResourceVisible.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x238fbf0
// XP2 pending 0x238fc50
PlotResourceVisible::~PlotResourceVisible() {
    /* XP2 assembly
    0x238fbf0: push   r15
    0x238fbf2: push   r14
    0x238fbf4: push   rbx
    0x238fbf5: mov    rbx,rdi
    0x238fbf8: mov    rax,QWORD PTR [rip+0x17811e1]        # 3b10de0 <vtable for GameEffects::Requirements::PlotResourceVisible+0xe1b30>
    0x238fbff: add    rax,0x10
    0x238fc03: mov    QWORD PTR [rbx],rax
    0x238fc06: lea    r14,[rbx+0xa0]
    0x238fc0d: mov    rdi,r14
    0x238fc10: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x238fc15: mov    rdi,r14
    0x238fc18: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238fc1d: mov    rdi,rbx
    0x238fc20: pop    rbx
    0x238fc21: pop    r14
    0x238fc23: pop    r15
    0x238fc25: jmp    1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x238fc2a: mov    r15,rax
    0x238fc2d: mov    rdi,r14
    0x238fc30: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238fc35: mov    rdi,rbx
    0x238fc38: call   1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x238fc3d: mov    rdi,r15
    0x238fc40: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x238fc50: push   rbx
    0x238fc51: mov    rbx,rdi
    0x238fc54: call   1e2bc10 <GameEffects::Requirements::PlotResourceVisible::~PlotResourceVisible()@plt>
    0x238fc59: mov    rdi,rbx
    0x238fc5c: pop    rbx
    0x238fc5d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x238fbf0);
}

// XP2 pending 0x238fc80
void PlotResourceVisible::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x238fc80: ret
    */
    xp2::unimplemented(0x238fc80);
}

} // namespace xp2::GameEffects::Requirements
