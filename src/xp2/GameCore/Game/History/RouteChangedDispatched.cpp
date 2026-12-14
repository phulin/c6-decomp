#include "xp2/GameCore/Game/History/RouteChangedDispatched.hpp"

namespace xp2::GameCore::Game::History {

// XP2 pending 0x29ed8d0
RouteChangedDispatched::~RouteChangedDispatched() {
    /* XP2 assembly
    0x29ed8d0: push   rbx
    0x29ed8d1: mov    rbx,rdi
    0x29ed8d4: call   1e5dd20 <GameCore::Game::History::IHistoricMomentDispatcher::~IHistoricMomentDispatcher()@plt>
    0x29ed8d9: mov    rdi,rbx
    0x29ed8dc: pop    rbx
    0x29ed8dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x29ed8d0);
}

// XP2 pending 0x29f3520
RouteChangedDispatched::RouteChangedDispatched() {
    /* XP2 assembly
    0x29f3520: push   rbx
    0x29f3521: mov    rbx,rdi
    0x29f3524: call   1f5ca10 <GameCore::Game::History::IHistoricMomentDispatcher::IHistoricMomentDispatcher()@plt>
    0x29f3529: mov    rax,QWORD PTR [rip+0x111d3a0]        # 3b108d0 <vtable for GameCore::Game::History::RouteChangedDispatched+0x3fc58>
    0x29f3530: add    rax,0x10
    0x29f3534: mov    QWORD PTR [rbx],rax
    0x29f3537: pop    rbx
    0x29f3538: ret
    */
    xp2::unimplemented(0x29f3520);
}

} // namespace xp2::GameCore::Game::History
