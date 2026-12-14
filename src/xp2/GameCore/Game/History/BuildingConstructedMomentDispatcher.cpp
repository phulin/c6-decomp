#include "xp2/GameCore/Game/History/BuildingConstructedMomentDispatcher.hpp"

namespace xp2::GameCore::Game::History {

// XP2 pending 0x29ed5b0
BuildingConstructedMomentDispatcher::~BuildingConstructedMomentDispatcher() {
    /* XP2 assembly
    0x29ed5b0: push   rbx
    0x29ed5b1: mov    rbx,rdi
    0x29ed5b4: call   1e5dd20 <GameCore::Game::History::IHistoricMomentDispatcher::~IHistoricMomentDispatcher()@plt>
    0x29ed5b9: mov    rdi,rbx
    0x29ed5bc: pop    rbx
    0x29ed5bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x29ed5b0);
}

// XP2 pending 0x29ef690
BuildingConstructedMomentDispatcher::BuildingConstructedMomentDispatcher() {
    /* XP2 assembly
    0x29ef690: push   rbx
    0x29ef691: mov    rbx,rdi
    0x29ef694: call   1f5ca10 <GameCore::Game::History::IHistoricMomentDispatcher::IHistoricMomentDispatcher()@plt>
    0x29ef699: mov    rax,QWORD PTR [rip+0x112b138]        # 3b1a7d8 <vtable for GameCore::Game::History::BuildingConstructedMomentDispatcher+0x4a2e0>
    0x29ef6a0: add    rax,0x10
    0x29ef6a4: mov    QWORD PTR [rbx],rax
    0x29ef6a7: pop    rbx
    0x29ef6a8: ret
    */
    xp2::unimplemented(0x29ef690);
}

} // namespace xp2::GameCore::Game::History
