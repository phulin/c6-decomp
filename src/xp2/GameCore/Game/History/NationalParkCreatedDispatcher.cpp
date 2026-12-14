#include "xp2/GameCore/Game/History/NationalParkCreatedDispatcher.hpp"

namespace xp2::GameCore::Game::History {

// XP2 pending 0x29ed830
NationalParkCreatedDispatcher::~NationalParkCreatedDispatcher() {
    /* XP2 assembly
    0x29ed830: push   rbx
    0x29ed831: mov    rbx,rdi
    0x29ed834: call   1e5dd20 <GameCore::Game::History::IHistoricMomentDispatcher::~IHistoricMomentDispatcher()@plt>
    0x29ed839: mov    rdi,rbx
    0x29ed83c: pop    rbx
    0x29ed83d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x29ed830);
}

// XP2 pending 0x29f27b0
NationalParkCreatedDispatcher::NationalParkCreatedDispatcher() {
    /* XP2 assembly
    0x29f27b0: push   rbx
    0x29f27b1: mov    rbx,rdi
    0x29f27b4: call   1f5ca10 <GameCore::Game::History::IHistoricMomentDispatcher::IHistoricMomentDispatcher()@plt>
    0x29f27b9: mov    rax,QWORD PTR [rip+0x111f0f0]        # 3b118b0 <vtable for GameCore::Game::History::NationalParkCreatedDispatcher+0x40dc8>
    0x29f27c0: add    rax,0x10
    0x29f27c4: mov    QWORD PTR [rbx],rax
    0x29f27c7: pop    rbx
    0x29f27c8: ret
    */
    xp2::unimplemented(0x29f27b0);
}

} // namespace xp2::GameCore::Game::History
