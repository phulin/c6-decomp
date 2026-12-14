#include "xp2/GameCore/Game/History/GovernmentEnactedMomentDispatcher.hpp"

namespace xp2::GameCore::Game::History {

// XP2 pending 0x29ed770
GovernmentEnactedMomentDispatcher::~GovernmentEnactedMomentDispatcher() {
    /* XP2 assembly
    0x29ed770: push   rbx
    0x29ed771: mov    rbx,rdi
    0x29ed774: call   1e5dd20 <GameCore::Game::History::IHistoricMomentDispatcher::~IHistoricMomentDispatcher()@plt>
    0x29ed779: mov    rdi,rbx
    0x29ed77c: pop    rbx
    0x29ed77d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x29ed770);
}

// XP2 pending 0x29f1db0
GovernmentEnactedMomentDispatcher::GovernmentEnactedMomentDispatcher() {
    /* XP2 assembly
    0x29f1db0: push   rbx
    0x29f1db1: mov    rbx,rdi
    0x29f1db4: call   1f5ca10 <GameCore::Game::History::IHistoricMomentDispatcher::IHistoricMomentDispatcher()@plt>
    0x29f1db9: mov    rax,QWORD PTR [rip+0x112c230]        # 3b1dff0 <vtable for GameCore::Game::History::GovernmentEnactedMomentDispatcher+0x4d698>
    0x29f1dc0: add    rax,0x10
    0x29f1dc4: mov    QWORD PTR [rbx],rax
    0x29f1dc7: pop    rbx
    0x29f1dc8: ret
    */
    xp2::unimplemented(0x29f1db0);
}

} // namespace xp2::GameCore::Game::History
