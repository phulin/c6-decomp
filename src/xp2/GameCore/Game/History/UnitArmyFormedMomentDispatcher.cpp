#include "xp2/GameCore/Game/History/UnitArmyFormedMomentDispatcher.hpp"

namespace xp2::GameCore::Game::History {

// XP2 pending 0x29ed950
UnitArmyFormedMomentDispatcher::~UnitArmyFormedMomentDispatcher() {
    /* XP2 assembly
    0x29ed950: push   rbx
    0x29ed951: mov    rbx,rdi
    0x29ed954: call   1e5dd20 <GameCore::Game::History::IHistoricMomentDispatcher::~IHistoricMomentDispatcher()@plt>
    0x29ed959: mov    rdi,rbx
    0x29ed95c: pop    rbx
    0x29ed95d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x29ed950);
}

// XP2 pending 0x29f3dc0
UnitArmyFormedMomentDispatcher::UnitArmyFormedMomentDispatcher() {
    /* XP2 assembly
    0x29f3dc0: push   rbx
    0x29f3dc1: mov    rbx,rdi
    0x29f3dc4: call   1f5ca10 <GameCore::Game::History::IHistoricMomentDispatcher::IHistoricMomentDispatcher()@plt>
    0x29f3dc9: mov    rax,QWORD PTR [rip+0x1119210]        # 3b0cfe0 <vtable for GameCore::Game::History::UnitArmyFormedMomentDispatcher+0x3c228>
    0x29f3dd0: add    rax,0x10
    0x29f3dd4: mov    QWORD PTR [rbx],rax
    0x29f3dd7: pop    rbx
    0x29f3dd8: ret
    */
    xp2::unimplemented(0x29f3dc0);
}

} // namespace xp2::GameCore::Game::History
