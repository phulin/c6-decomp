#include "xp2/GameCore/Game/History/WorldCongressResolutionBidSuccessful.hpp"

namespace xp2::GameCore::Game::History {

// XP2 pending 0x29ed9d0
WorldCongressResolutionBidSuccessful::~WorldCongressResolutionBidSuccessful() {
    /* XP2 assembly
    0x29ed9d0: push   rbx
    0x29ed9d1: mov    rbx,rdi
    0x29ed9d4: call   1e5dd20 <GameCore::Game::History::IHistoricMomentDispatcher::~IHistoricMomentDispatcher()@plt>
    0x29ed9d9: mov    rdi,rbx
    0x29ed9dc: pop    rbx
    0x29ed9dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x29ed9d0);
}

// XP2 pending 0x29f4d30
WorldCongressResolutionBidSuccessful::WorldCongressResolutionBidSuccessful() {
    /* XP2 assembly
    0x29f4d30: push   rbx
    0x29f4d31: mov    rbx,rdi
    0x29f4d34: call   1f5ca10 <GameCore::Game::History::IHistoricMomentDispatcher::IHistoricMomentDispatcher()@plt>
    0x29f4d39: mov    rax,QWORD PTR [rip+0x11269a8]        # 3b1b6e8 <vtable for GameCore::Game::History::WorldCongressResolutionBidSuccessful+0x4a7f0>
    0x29f4d40: add    rax,0x10
    0x29f4d44: mov    QWORD PTR [rbx],rax
    0x29f4d47: pop    rbx
    0x29f4d48: ret
    */
    xp2::unimplemented(0x29f4d30);
}

} // namespace xp2::GameCore::Game::History
