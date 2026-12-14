#include "xp2/GameCore/Game/History/EmergencyEndedMomentDispatcher.hpp"

namespace xp2::GameCore::Game::History {

// XP2 pending 0x29ed730
EmergencyEndedMomentDispatcher::~EmergencyEndedMomentDispatcher() {
    /* XP2 assembly
    0x29ed730: push   rbx
    0x29ed731: mov    rbx,rdi
    0x29ed734: call   1e5dd20 <GameCore::Game::History::IHistoricMomentDispatcher::~IHistoricMomentDispatcher()@plt>
    0x29ed739: mov    rdi,rbx
    0x29ed73c: pop    rbx
    0x29ed73d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x29ed730);
}

// XP2 pending 0x29f18d0
EmergencyEndedMomentDispatcher::EmergencyEndedMomentDispatcher() {
    /* XP2 assembly
    0x29f18d0: push   rbx
    0x29f18d1: mov    rbx,rdi
    0x29f18d4: call   1f5ca10 <GameCore::Game::History::IHistoricMomentDispatcher::IHistoricMomentDispatcher()@plt>
    0x29f18d9: mov    rax,QWORD PTR [rip+0x111fed0]        # 3b117b0 <vtable for GameCore::Game::History::EmergencyEndedMomentDispatcher+0x40ef8>
    0x29f18e0: add    rax,0x10
    0x29f18e4: mov    QWORD PTR [rbx],rax
    0x29f18e7: pop    rbx
    0x29f18e8: ret
    */
    xp2::unimplemented(0x29f18d0);
}

} // namespace xp2::GameCore::Game::History
