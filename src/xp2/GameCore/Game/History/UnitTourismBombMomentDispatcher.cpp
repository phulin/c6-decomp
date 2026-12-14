#include "xp2/GameCore/Game/History/UnitTourismBombMomentDispatcher.hpp"

namespace xp2::GameCore::Game::History {

// XP2 pending 0x29ed9b0
UnitTourismBombMomentDispatcher::~UnitTourismBombMomentDispatcher() {
    /* XP2 assembly
    0x29ed9b0: push   rbx
    0x29ed9b1: mov    rbx,rdi
    0x29ed9b4: call   1e5dd20 <GameCore::Game::History::IHistoricMomentDispatcher::~IHistoricMomentDispatcher()@plt>
    0x29ed9b9: mov    rdi,rbx
    0x29ed9bc: pop    rbx
    0x29ed9bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x29ed9b0);
}

// XP2 pending 0x29f47e0
UnitTourismBombMomentDispatcher::UnitTourismBombMomentDispatcher() {
    /* XP2 assembly
    0x29f47e0: push   rbx
    0x29f47e1: mov    rbx,rdi
    0x29f47e4: call   1f5ca10 <GameCore::Game::History::IHistoricMomentDispatcher::IHistoricMomentDispatcher()@plt>
    0x29f47e9: mov    rax,QWORD PTR [rip+0x112d2a8]        # 3b21a98 <vtable for GameCore::Game::History::UnitTourismBombMomentDispatcher+0x50bf0>
    0x29f47f0: add    rax,0x10
    0x29f47f4: mov    QWORD PTR [rbx],rax
    0x29f47f7: pop    rbx
    0x29f47f8: ret
    */
    xp2::unimplemented(0x29f47e0);
}

} // namespace xp2::GameCore::Game::History
