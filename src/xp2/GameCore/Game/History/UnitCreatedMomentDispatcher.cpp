#include "xp2/GameCore/Game/History/UnitCreatedMomentDispatcher.hpp"

namespace xp2::GameCore::Game::History {

// XP2 pending 0x29ed990
UnitCreatedMomentDispatcher::~UnitCreatedMomentDispatcher() {
    /* XP2 assembly
    0x29ed990: push   rbx
    0x29ed991: mov    rbx,rdi
    0x29ed994: call   1e5dd20 <GameCore::Game::History::IHistoricMomentDispatcher::~IHistoricMomentDispatcher()@plt>
    0x29ed999: mov    rdi,rbx
    0x29ed99c: pop    rbx
    0x29ed99d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x29ed990);
}

// XP2 pending 0x29f42a0
UnitCreatedMomentDispatcher::UnitCreatedMomentDispatcher() {
    /* XP2 assembly
    0x29f42a0: push   rbx
    0x29f42a1: mov    rbx,rdi
    0x29f42a4: call   1f5ca10 <GameCore::Game::History::IHistoricMomentDispatcher::IHistoricMomentDispatcher()@plt>
    0x29f42a9: mov    rax,QWORD PTR [rip+0x112c2f0]        # 3b205a0 <vtable for GameCore::Game::History::UnitCreatedMomentDispatcher+0x4f748>
    0x29f42b0: add    rax,0x10
    0x29f42b4: mov    QWORD PTR [rbx],rax
    0x29f42b7: pop    rbx
    0x29f42b8: ret
    */
    xp2::unimplemented(0x29f42a0);
}

} // namespace xp2::GameCore::Game::History
