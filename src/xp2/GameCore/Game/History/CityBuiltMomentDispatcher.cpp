#include "xp2/GameCore/Game/History/CityBuiltMomentDispatcher.hpp"

namespace xp2::GameCore::Game::History {

// XP2 pending 0x29ed5d0
CityBuiltMomentDispatcher::~CityBuiltMomentDispatcher() {
    /* XP2 assembly
    0x29ed5d0: push   rbx
    0x29ed5d1: mov    rbx,rdi
    0x29ed5d4: call   1e5dd20 <GameCore::Game::History::IHistoricMomentDispatcher::~IHistoricMomentDispatcher()@plt>
    0x29ed5d9: mov    rdi,rbx
    0x29ed5dc: pop    rbx
    0x29ed5dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x29ed5d0);
}

// XP2 pending 0x29ef810
CityBuiltMomentDispatcher::CityBuiltMomentDispatcher() {
    /* XP2 assembly
    0x29ef810: push   rbx
    0x29ef811: mov    rbx,rdi
    0x29ef814: call   1f5ca10 <GameCore::Game::History::IHistoricMomentDispatcher::IHistoricMomentDispatcher()@plt>
    0x29ef819: mov    rax,QWORD PTR [rip+0x11196a8]        # 3b08ec8 <vtable for GameCore::Game::History::CityBuiltMomentDispatcher+0x38980>
    0x29ef820: add    rax,0x10
    0x29ef824: mov    QWORD PTR [rbx],rax
    0x29ef827: pop    rbx
    0x29ef828: ret
    */
    xp2::unimplemented(0x29ef810);
}

} // namespace xp2::GameCore::Game::History
