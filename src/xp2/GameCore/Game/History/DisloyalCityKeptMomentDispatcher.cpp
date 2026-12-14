#include "xp2/GameCore/Game/History/DisloyalCityKeptMomentDispatcher.hpp"

namespace xp2::GameCore::Game::History {

// XP2 pending 0x29ed6f0
DisloyalCityKeptMomentDispatcher::~DisloyalCityKeptMomentDispatcher() {
    /* XP2 assembly
    0x29ed6f0: push   rbx
    0x29ed6f1: mov    rbx,rdi
    0x29ed6f4: call   1e5dd20 <GameCore::Game::History::IHistoricMomentDispatcher::~IHistoricMomentDispatcher()@plt>
    0x29ed6f9: mov    rdi,rbx
    0x29ed6fc: pop    rbx
    0x29ed6fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x29ed6f0);
}

// XP2 pending 0x29f1510
DisloyalCityKeptMomentDispatcher::DisloyalCityKeptMomentDispatcher() {
    /* XP2 assembly
    0x29f1510: push   rbx
    0x29f1511: mov    rbx,rdi
    0x29f1514: call   1f5ca10 <GameCore::Game::History::IHistoricMomentDispatcher::IHistoricMomentDispatcher()@plt>
    0x29f1519: mov    rax,QWORD PTR [rip+0x1119658]        # 3b0ab78 <vtable for GameCore::Game::History::DisloyalCityKeptMomentDispatcher+0x3a360>
    0x29f1520: add    rax,0x10
    0x29f1524: mov    QWORD PTR [rbx],rax
    0x29f1527: pop    rbx
    0x29f1528: ret
    */
    xp2::unimplemented(0x29f1510);
}

} // namespace xp2::GameCore::Game::History
