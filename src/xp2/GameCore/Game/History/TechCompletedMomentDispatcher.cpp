#include "xp2/GameCore/Game/History/TechCompletedMomentDispatcher.hpp"

namespace xp2::GameCore::Game::History {

// XP2 pending 0x29ed8f0
TechCompletedMomentDispatcher::~TechCompletedMomentDispatcher() {
    /* XP2 assembly
    0x29ed8f0: push   rbx
    0x29ed8f1: mov    rbx,rdi
    0x29ed8f4: call   1e5dd20 <GameCore::Game::History::IHistoricMomentDispatcher::~IHistoricMomentDispatcher()@plt>
    0x29ed8f9: mov    rdi,rbx
    0x29ed8fc: pop    rbx
    0x29ed8fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x29ed8f0);
}

// XP2 pending 0x29f3780
TechCompletedMomentDispatcher::TechCompletedMomentDispatcher() {
    /* XP2 assembly
    0x29f3780: push   rbx
    0x29f3781: mov    rbx,rdi
    0x29f3784: call   1f5ca10 <GameCore::Game::History::IHistoricMomentDispatcher::IHistoricMomentDispatcher()@plt>
    0x29f3789: mov    rax,QWORD PTR [rip+0x1116408]        # 3b09b98 <vtable for GameCore::Game::History::TechCompletedMomentDispatcher+0x38ed0>
    0x29f3790: add    rax,0x10
    0x29f3794: mov    QWORD PTR [rbx],rax
    0x29f3797: pop    rbx
    0x29f3798: ret
    */
    xp2::unimplemented(0x29f3780);
}

} // namespace xp2::GameCore::Game::History
