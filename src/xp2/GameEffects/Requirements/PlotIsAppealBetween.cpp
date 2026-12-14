#include "xp2/GameEffects/Requirements/PlotIsAppealBetween.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x238e400
// XP2 pending 0x238e460
PlotIsAppealBetween::~PlotIsAppealBetween() {
    /* XP2 assembly
    0x238e400: push   r15
    0x238e402: push   r14
    0x238e404: push   rbx
    0x238e405: mov    rbx,rdi
    0x238e408: mov    rax,QWORD PTR [rip+0x178ebd1]        # 3b1cfe0 <vtable for GameEffects::Requirements::PlotIsAppealBetween+0xee260>
    0x238e40f: add    rax,0x10
    0x238e413: mov    QWORD PTR [rbx],rax
    0x238e416: lea    r14,[rbx+0xa8]
    0x238e41d: mov    rdi,r14
    0x238e420: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x238e425: mov    rdi,r14
    0x238e428: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238e42d: mov    rdi,rbx
    0x238e430: pop    rbx
    0x238e431: pop    r14
    0x238e433: pop    r15
    0x238e435: jmp    1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x238e43a: mov    r15,rax
    0x238e43d: mov    rdi,r14
    0x238e440: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238e445: mov    rdi,rbx
    0x238e448: call   1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x238e44d: mov    rdi,r15
    0x238e450: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x238e460: push   rbx
    0x238e461: mov    rbx,rdi
    0x238e464: call   1e2c060 <GameEffects::Requirements::PlotIsAppealBetween::~PlotIsAppealBetween()@plt>
    0x238e469: mov    rdi,rbx
    0x238e46c: pop    rbx
    0x238e46d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x238e400);
}

// XP2 pending 0x238e480
const char * PlotIsAppealBetween::GetTypeName() {
    /* XP2 assembly
    0x238e480: lea    rax,[rip+0xa8610f]        # 2e14596 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x2ae6>
    0x238e487: ret
    */
    xp2::unimplemented(0x238e480);
}

// XP2 pending 0x238e490
void PlotIsAppealBetween::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x238e490: ret
    */
    xp2::unimplemented(0x238e490);
}

} // namespace xp2::GameEffects::Requirements
