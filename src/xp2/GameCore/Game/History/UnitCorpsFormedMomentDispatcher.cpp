#include "xp2/GameCore/Game/History/UnitCorpsFormedMomentDispatcher.hpp"

namespace xp2::GameCore::Game::History {

// XP2 pending 0x29ed970
UnitCorpsFormedMomentDispatcher::~UnitCorpsFormedMomentDispatcher() {
    /* XP2 assembly
    0x29ed970: push   rbx
    0x29ed971: mov    rbx,rdi
    0x29ed974: call   1e5dd20 <GameCore::Game::History::IHistoricMomentDispatcher::~IHistoricMomentDispatcher()@plt>
    0x29ed979: mov    rdi,rbx
    0x29ed97c: pop    rbx
    0x29ed97d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x29ed970);
}

// XP2 pending 0x29f4030
UnitCorpsFormedMomentDispatcher::UnitCorpsFormedMomentDispatcher() {
    /* XP2 assembly
    0x29f4030: push   rbx
    0x29f4031: mov    rbx,rdi
    0x29f4034: call   1f5ca10 <GameCore::Game::History::IHistoricMomentDispatcher::IHistoricMomentDispatcher()@plt>
    0x29f4039: mov    rax,QWORD PTR [rip+0x112b500]        # 3b1f540 <vtable for GameCore::Game::History::UnitCorpsFormedMomentDispatcher+0x4e738>
    0x29f4040: add    rax,0x10
    0x29f4044: mov    QWORD PTR [rbx],rax
    0x29f4047: pop    rbx
    0x29f4048: ret
    */
    xp2::unimplemented(0x29f4030);
}

} // namespace xp2::GameCore::Game::History
