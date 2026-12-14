#include "xp2/GameCore/Game/History/ProjectCompletedMomentDispatcher.hpp"

namespace xp2::GameCore::Game::History {

// XP2 pending 0x29ed850
ProjectCompletedMomentDispatcher::~ProjectCompletedMomentDispatcher() {
    /* XP2 assembly
    0x29ed850: push   rbx
    0x29ed851: mov    rbx,rdi
    0x29ed854: call   1e5dd20 <GameCore::Game::History::IHistoricMomentDispatcher::~IHistoricMomentDispatcher()@plt>
    0x29ed859: mov    rdi,rbx
    0x29ed85c: pop    rbx
    0x29ed85d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x29ed850);
}

// XP2 pending 0x29f2a80
ProjectCompletedMomentDispatcher::ProjectCompletedMomentDispatcher() {
    /* XP2 assembly
    0x29f2a80: push   rbx
    0x29f2a81: mov    rbx,rdi
    0x29f2a84: call   1f5ca10 <GameCore::Game::History::IHistoricMomentDispatcher::IHistoricMomentDispatcher()@plt>
    0x29f2a89: mov    rax,QWORD PTR [rip+0x11240b0]        # 3b16b40 <vtable for GameCore::Game::History::ProjectCompletedMomentDispatcher+0x46008>
    0x29f2a90: add    rax,0x10
    0x29f2a94: mov    QWORD PTR [rbx],rax
    0x29f2a97: pop    rbx
    0x29f2a98: ret
    */
    xp2::unimplemented(0x29f2a80);
}

} // namespace xp2::GameCore::Game::History
