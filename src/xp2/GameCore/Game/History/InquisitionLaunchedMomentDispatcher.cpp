#include "xp2/GameCore/Game/History/InquisitionLaunchedMomentDispatcher.hpp"

namespace xp2::GameCore::Game::History {

// XP2 pending 0x29ed810
InquisitionLaunchedMomentDispatcher::~InquisitionLaunchedMomentDispatcher() {
    /* XP2 assembly
    0x29ed810: push   rbx
    0x29ed811: mov    rbx,rdi
    0x29ed814: call   1e5dd20 <GameCore::Game::History::IHistoricMomentDispatcher::~IHistoricMomentDispatcher()@plt>
    0x29ed819: mov    rdi,rbx
    0x29ed81c: pop    rbx
    0x29ed81d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x29ed810);
}

// XP2 pending 0x29f2540
InquisitionLaunchedMomentDispatcher::InquisitionLaunchedMomentDispatcher() {
    /* XP2 assembly
    0x29f2540: push   rbx
    0x29f2541: mov    rbx,rdi
    0x29f2544: call   1f5ca10 <GameCore::Game::History::IHistoricMomentDispatcher::IHistoricMomentDispatcher()@plt>
    0x29f2549: mov    rax,QWORD PTR [rip+0x1120de0]        # 3b13330 <vtable for GameCore::Game::History::InquisitionLaunchedMomentDispatcher+0x42898>
    0x29f2550: add    rax,0x10
    0x29f2554: mov    QWORD PTR [rbx],rax
    0x29f2557: pop    rbx
    0x29f2558: ret
    */
    xp2::unimplemented(0x29f2540);
}

} // namespace xp2::GameCore::Game::History
