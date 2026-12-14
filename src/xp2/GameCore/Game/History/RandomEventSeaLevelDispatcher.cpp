#include "xp2/GameCore/Game/History/RandomEventSeaLevelDispatcher.hpp"

namespace xp2::GameCore::Game::History {

// XP2 pending 0x29ed870
RandomEventSeaLevelDispatcher::~RandomEventSeaLevelDispatcher() {
    /* XP2 assembly
    0x29ed870: push   rbx
    0x29ed871: mov    rbx,rdi
    0x29ed874: call   1e5dd20 <GameCore::Game::History::IHistoricMomentDispatcher::~IHistoricMomentDispatcher()@plt>
    0x29ed879: mov    rdi,rbx
    0x29ed87c: pop    rbx
    0x29ed87d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x29ed870);
}

// XP2 pending 0x29f2bf0
RandomEventSeaLevelDispatcher::RandomEventSeaLevelDispatcher() {
    /* XP2 assembly
    0x29f2bf0: push   rbx
    0x29f2bf1: mov    rbx,rdi
    0x29f2bf4: call   1f5ca10 <GameCore::Game::History::IHistoricMomentDispatcher::IHistoricMomentDispatcher()@plt>
    0x29f2bf9: mov    rax,QWORD PTR [rip+0x11235a0]        # 3b161a0 <vtable for GameCore::Game::History::RandomEventSeaLevelDispatcher+0x45618>
    0x29f2c00: add    rax,0x10
    0x29f2c04: mov    QWORD PTR [rbx],rax
    0x29f2c07: pop    rbx
    0x29f2c08: ret
    */
    xp2::unimplemented(0x29f2bf0);
}

} // namespace xp2::GameCore::Game::History
