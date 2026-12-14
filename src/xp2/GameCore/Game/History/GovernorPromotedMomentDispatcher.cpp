#include "xp2/GameCore/Game/History/GovernorPromotedMomentDispatcher.hpp"

namespace xp2::GameCore::Game::History {

// XP2 pending 0x29ed7b0
GovernorPromotedMomentDispatcher::~GovernorPromotedMomentDispatcher() {
    /* XP2 assembly
    0x29ed7b0: push   rbx
    0x29ed7b1: mov    rbx,rdi
    0x29ed7b4: call   1e5dd20 <GameCore::Game::History::IHistoricMomentDispatcher::~IHistoricMomentDispatcher()@plt>
    0x29ed7b9: mov    rdi,rbx
    0x29ed7bc: pop    rbx
    0x29ed7bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x29ed7b0);
}

// XP2 pending 0x29f1f00
GovernorPromotedMomentDispatcher::GovernorPromotedMomentDispatcher() {
    /* XP2 assembly
    0x29f1f00: push   rbx
    0x29f1f01: mov    rbx,rdi
    0x29f1f04: call   1f5ca10 <GameCore::Game::History::IHistoricMomentDispatcher::IHistoricMomentDispatcher()@plt>
    0x29f1f09: mov    rax,QWORD PTR [rip+0x112e870]        # 3b20780 <vtable for GameCore::Game::History::GovernorPromotedMomentDispatcher+0x4fdd8>
    0x29f1f10: add    rax,0x10
    0x29f1f14: mov    QWORD PTR [rbx],rax
    0x29f1f17: pop    rbx
    0x29f1f18: ret
    */
    xp2::unimplemented(0x29f1f00);
}

} // namespace xp2::GameCore::Game::History
