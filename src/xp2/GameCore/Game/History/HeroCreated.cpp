#include "xp2/GameCore/Game/History/HeroCreated.hpp"

namespace xp2::GameCore::Game::History {

// XP2 pending 0x29ed4d0
HeroCreated::~HeroCreated() {
    /* XP2 assembly
    0x29ed4d0: push   rbx
    0x29ed4d1: mov    rbx,rdi
    0x29ed4d4: call   1e5dd20 <GameCore::Game::History::IHistoricMomentDispatcher::~IHistoricMomentDispatcher()@plt>
    0x29ed4d9: mov    rdi,rbx
    0x29ed4dc: pop    rbx
    0x29ed4dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x29ed4d0);
}

// XP2 pending 0x29ee420
HeroCreated::HeroCreated() {
    /* XP2 assembly
    0x29ee420: push   rbx
    0x29ee421: mov    rbx,rdi
    0x29ee424: call   1f5ca10 <GameCore::Game::History::IHistoricMomentDispatcher::IHistoricMomentDispatcher()@plt>
    0x29ee429: mov    rax,QWORD PTR [rip+0x111c140]        # 3b0a570 <vtable for GameCore::Game::History::HeroCreated+0x3a210>
    0x29ee430: add    rax,0x10
    0x29ee434: mov    QWORD PTR [rbx],rax
    0x29ee437: pop    rbx
    0x29ee438: ret
    */
    xp2::unimplemented(0x29ee420);
}

} // namespace xp2::GameCore::Game::History
