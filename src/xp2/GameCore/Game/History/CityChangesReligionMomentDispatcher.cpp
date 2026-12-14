#include "xp2/GameCore/Game/History/CityChangesReligionMomentDispatcher.hpp"

namespace xp2::GameCore::Game::History {

// XP2 pending 0x29ed5f0
CityChangesReligionMomentDispatcher::~CityChangesReligionMomentDispatcher() {
    /* XP2 assembly
    0x29ed5f0: push   rbx
    0x29ed5f1: mov    rbx,rdi
    0x29ed5f4: call   1e5dd20 <GameCore::Game::History::IHistoricMomentDispatcher::~IHistoricMomentDispatcher()@plt>
    0x29ed5f9: mov    rdi,rbx
    0x29ed5fc: pop    rbx
    0x29ed5fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x29ed5f0);
}

// XP2 pending 0x29efc90
CityChangesReligionMomentDispatcher::CityChangesReligionMomentDispatcher() {
    /* XP2 assembly
    0x29efc90: push   rbx
    0x29efc91: mov    rbx,rdi
    0x29efc94: call   1f5ca10 <GameCore::Game::History::IHistoricMomentDispatcher::IHistoricMomentDispatcher()@plt>
    0x29efc99: mov    rax,QWORD PTR [rip+0x112e568]        # 3b1e208 <vtable for GameCore::Game::History::CityChangesReligionMomentDispatcher+0x4dc70>
    0x29efca0: add    rax,0x10
    0x29efca4: mov    QWORD PTR [rbx],rax
    0x29efca7: pop    rbx
    0x29efca8: ret
    */
    xp2::unimplemented(0x29efc90);
}

} // namespace xp2::GameCore::Game::History
