#include "xp2/GameCore/Game/History/CivicCompletedMomentDispatcher.hpp"

namespace xp2::GameCore::Game::History {

// XP2 pending 0x29ed670
CivicCompletedMomentDispatcher::~CivicCompletedMomentDispatcher() {
    /* XP2 assembly
    0x29ed670: push   rbx
    0x29ed671: mov    rbx,rdi
    0x29ed674: call   1e5dd20 <GameCore::Game::History::IHistoricMomentDispatcher::~IHistoricMomentDispatcher()@plt>
    0x29ed679: mov    rdi,rbx
    0x29ed67c: pop    rbx
    0x29ed67d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x29ed670);
}

// XP2 pending 0x29f0a20
CivicCompletedMomentDispatcher::CivicCompletedMomentDispatcher() {
    /* XP2 assembly
    0x29f0a20: push   rbx
    0x29f0a21: mov    rbx,rdi
    0x29f0a24: call   1f5ca10 <GameCore::Game::History::IHistoricMomentDispatcher::IHistoricMomentDispatcher()@plt>
    0x29f0a29: mov    rax,QWORD PTR [rip+0x112dbc0]        # 3b1e5f0 <vtable for GameCore::Game::History::CivicCompletedMomentDispatcher+0x4df18>
    0x29f0a30: add    rax,0x10
    0x29f0a34: mov    QWORD PTR [rbx],rax
    0x29f0a37: pop    rbx
    0x29f0a38: ret
    */
    xp2::unimplemented(0x29f0a20);
}

} // namespace xp2::GameCore::Game::History
