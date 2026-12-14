#include "xp2/GameCore/Game/History/UnitPromotedMomentDispatcher.hpp"

namespace xp2::GameCore::Game::History {

// XP2 pending 0x29ed930
UnitPromotedMomentDispatcher::~UnitPromotedMomentDispatcher() {
    /* XP2 assembly
    0x29ed930: push   rbx
    0x29ed931: mov    rbx,rdi
    0x29ed934: call   1e5dd20 <GameCore::Game::History::IHistoricMomentDispatcher::~IHistoricMomentDispatcher()@plt>
    0x29ed939: mov    rdi,rbx
    0x29ed93c: pop    rbx
    0x29ed93d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x29ed930);
}

// XP2 pending 0x29f3c70
UnitPromotedMomentDispatcher::UnitPromotedMomentDispatcher() {
    /* XP2 assembly
    0x29f3c70: push   rbx
    0x29f3c71: mov    rbx,rdi
    0x29f3c74: call   1f5ca10 <GameCore::Game::History::IHistoricMomentDispatcher::IHistoricMomentDispatcher()@plt>
    0x29f3c79: mov    rax,QWORD PTR [rip+0x11169e0]        # 3b0a660 <vtable for GameCore::Game::History::UnitPromotedMomentDispatcher+0x398f8>
    0x29f3c80: add    rax,0x10
    0x29f3c84: mov    QWORD PTR [rbx],rax
    0x29f3c87: pop    rbx
    0x29f3c88: ret
    */
    xp2::unimplemented(0x29f3c70);
}

} // namespace xp2::GameCore::Game::History
