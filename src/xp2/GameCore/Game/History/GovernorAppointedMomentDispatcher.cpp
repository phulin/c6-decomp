#include "xp2/GameCore/Game/History/GovernorAppointedMomentDispatcher.hpp"

namespace xp2::GameCore::Game::History {

// XP2 pending 0x29ed7d0
GovernorAppointedMomentDispatcher::~GovernorAppointedMomentDispatcher() {
    /* XP2 assembly
    0x29ed7d0: push   rbx
    0x29ed7d1: mov    rbx,rdi
    0x29ed7d4: call   1e5dd20 <GameCore::Game::History::IHistoricMomentDispatcher::~IHistoricMomentDispatcher()@plt>
    0x29ed7d9: mov    rdi,rbx
    0x29ed7dc: pop    rbx
    0x29ed7dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x29ed7d0);
}

// XP2 pending 0x29f2170
GovernorAppointedMomentDispatcher::GovernorAppointedMomentDispatcher() {
    /* XP2 assembly
    0x29f2170: push   rbx
    0x29f2171: mov    rbx,rdi
    0x29f2174: call   1f5ca10 <GameCore::Game::History::IHistoricMomentDispatcher::IHistoricMomentDispatcher()@plt>
    0x29f2179: mov    rax,QWORD PTR [rip+0x11203f8]        # 3b12578 <vtable for GameCore::Game::History::GovernorAppointedMomentDispatcher+0x41b80>
    0x29f2180: add    rax,0x10
    0x29f2184: mov    QWORD PTR [rbx],rax
    0x29f2187: pop    rbx
    0x29f2188: ret
    */
    xp2::unimplemented(0x29f2170);
}

} // namespace xp2::GameCore::Game::History
