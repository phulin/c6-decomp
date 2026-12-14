#include "xp2/GameCore/Game/History/CityTransferredMomentDispatcher.hpp"

namespace xp2::GameCore::Game::History {

// XP2 pending 0x29ed650
CityTransferredMomentDispatcher::~CityTransferredMomentDispatcher() {
    /* XP2 assembly
    0x29ed650: push   rbx
    0x29ed651: mov    rbx,rdi
    0x29ed654: call   1e5dd20 <GameCore::Game::History::IHistoricMomentDispatcher::~IHistoricMomentDispatcher()@plt>
    0x29ed659: mov    rdi,rbx
    0x29ed65c: pop    rbx
    0x29ed65d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x29ed650);
}

// XP2 pending 0x29f07b0
CityTransferredMomentDispatcher::CityTransferredMomentDispatcher() {
    /* XP2 assembly
    0x29f07b0: push   rbx
    0x29f07b1: mov    rbx,rdi
    0x29f07b4: call   1f5ca10 <GameCore::Game::History::IHistoricMomentDispatcher::IHistoricMomentDispatcher()@plt>
    0x29f07b9: mov    rax,QWORD PTR [rip+0x1128d18]        # 3b194d8 <vtable for GameCore::Game::History::CityTransferredMomentDispatcher+0x48e50>
    0x29f07c0: add    rax,0x10
    0x29f07c4: mov    QWORD PTR [rbx],rax
    0x29f07c7: pop    rbx
    0x29f07c8: ret
    */
    xp2::unimplemented(0x29f07b0);
}

} // namespace xp2::GameCore::Game::History
