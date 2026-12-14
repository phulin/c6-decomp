#include "xp2/GameCore/Game/History/WorldCongressResolutionVoteSuccessful.hpp"

namespace xp2::GameCore::Game::History {

// XP2 pending 0x29ed9f0
WorldCongressResolutionVoteSuccessful::~WorldCongressResolutionVoteSuccessful() {
    /* XP2 assembly
    0x29ed9f0: push   rbx
    0x29ed9f1: mov    rbx,rdi
    0x29ed9f4: call   1e5dd20 <GameCore::Game::History::IHistoricMomentDispatcher::~IHistoricMomentDispatcher()@plt>
    0x29ed9f9: mov    rdi,rbx
    0x29ed9fc: pop    rbx
    0x29ed9fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x29ed9f0);
}

// XP2 pending 0x29f4fa0
WorldCongressResolutionVoteSuccessful::WorldCongressResolutionVoteSuccessful() {
    /* XP2 assembly
    0x29f4fa0: push   rbx
    0x29f4fa1: mov    rbx,rdi
    0x29f4fa4: call   1f5ca10 <GameCore::Game::History::IHistoricMomentDispatcher::IHistoricMomentDispatcher()@plt>
    0x29f4fa9: mov    rax,QWORD PTR [rip+0x1118158]        # 3b0d108 <vtable for GameCore::Game::History::WorldCongressResolutionVoteSuccessful+0x3c1c0>
    0x29f4fb0: add    rax,0x10
    0x29f4fb4: mov    QWORD PTR [rbx],rax
    0x29f4fb7: pop    rbx
    0x29f4fb8: ret
    */
    xp2::unimplemented(0x29f4fa0);
}

} // namespace xp2::GameCore::Game::History
