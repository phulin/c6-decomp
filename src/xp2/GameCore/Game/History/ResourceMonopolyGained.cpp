#include "xp2/GameCore/Game/History/ResourceMonopolyGained.hpp"

namespace xp2::GameCore::Game::History {

// XP2 pending 0x29ed550
ResourceMonopolyGained::~ResourceMonopolyGained() {
    /* XP2 assembly
    0x29ed550: push   rbx
    0x29ed551: mov    rbx,rdi
    0x29ed554: call   1e5dd20 <GameCore::Game::History::IHistoricMomentDispatcher::~IHistoricMomentDispatcher()@plt>
    0x29ed559: mov    rdi,rbx
    0x29ed55c: pop    rbx
    0x29ed55d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x29ed550);
}

// XP2 pending 0x29eeb70
ResourceMonopolyGained::ResourceMonopolyGained() {
    /* XP2 assembly
    0x29eeb70: push   rbx
    0x29eeb71: mov    rbx,rdi
    0x29eeb74: call   1f5ca10 <GameCore::Game::History::IHistoricMomentDispatcher::IHistoricMomentDispatcher()@plt>
    0x29eeb79: mov    rax,QWORD PTR [rip+0x1132130]        # 3b20cb0 <vtable for GameCore::Game::History::ResourceMonopolyGained+0x508a8>
    0x29eeb80: add    rax,0x10
    0x29eeb84: mov    QWORD PTR [rbx],rax
    0x29eeb87: pop    rbx
    0x29eeb88: ret
    */
    xp2::unimplemented(0x29eeb70);
}

} // namespace xp2::GameCore::Game::History
