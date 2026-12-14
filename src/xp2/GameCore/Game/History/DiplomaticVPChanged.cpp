#include "xp2/GameCore/Game/History/DiplomaticVPChanged.hpp"

namespace xp2::GameCore::Game::History {

// XP2 pending 0x29ed6d0
DiplomaticVPChanged::~DiplomaticVPChanged() {
    /* XP2 assembly
    0x29ed6d0: push   rbx
    0x29ed6d1: mov    rbx,rdi
    0x29ed6d4: call   1e5dd20 <GameCore::Game::History::IHistoricMomentDispatcher::~IHistoricMomentDispatcher()@plt>
    0x29ed6d9: mov    rdi,rbx
    0x29ed6dc: pop    rbx
    0x29ed6dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x29ed6d0);
}

// XP2 pending 0x29f11a0
DiplomaticVPChanged::DiplomaticVPChanged() {
    /* XP2 assembly
    0x29f11a0: push   rbx
    0x29f11a1: mov    rbx,rdi
    0x29f11a4: call   1f5ca10 <GameCore::Game::History::IHistoricMomentDispatcher::IHistoricMomentDispatcher()@plt>
    0x29f11a9: mov    rax,QWORD PTR [rip+0x11165c8]        # 3b07778 <vtable for GameCore::Game::History::DiplomaticVPChanged+0x36fb0>
    0x29f11b0: add    rax,0x10
    0x29f11b4: mov    QWORD PTR [rbx],rax
    0x29f11b7: pop    rbx
    0x29f11b8: ret
    */
    xp2::unimplemented(0x29f11a0);
}

} // namespace xp2::GameCore::Game::History
