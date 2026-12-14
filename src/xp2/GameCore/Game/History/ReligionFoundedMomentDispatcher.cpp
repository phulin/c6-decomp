#include "xp2/GameCore/Game/History/ReligionFoundedMomentDispatcher.hpp"

namespace xp2::GameCore::Game::History {

// XP2 pending 0x29ed890
ReligionFoundedMomentDispatcher::~ReligionFoundedMomentDispatcher() {
    /* XP2 assembly
    0x29ed890: push   rbx
    0x29ed891: mov    rbx,rdi
    0x29ed894: call   1e5dd20 <GameCore::Game::History::IHistoricMomentDispatcher::~IHistoricMomentDispatcher()@plt>
    0x29ed899: mov    rdi,rbx
    0x29ed89c: pop    rbx
    0x29ed89d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x29ed890);
}

// XP2 pending 0x29f2f50
ReligionFoundedMomentDispatcher::ReligionFoundedMomentDispatcher() {
    /* XP2 assembly
    0x29f2f50: push   rbx
    0x29f2f51: mov    rbx,rdi
    0x29f2f54: call   1f5ca10 <GameCore::Game::History::IHistoricMomentDispatcher::IHistoricMomentDispatcher()@plt>
    0x29f2f59: mov    rax,QWORD PTR [rip+0x112d298]        # 3b201f8 <vtable for GameCore::Game::History::ReligionFoundedMomentDispatcher+0x4f620>
    0x29f2f60: add    rax,0x10
    0x29f2f64: mov    QWORD PTR [rbx],rax
    0x29f2f67: pop    rbx
    0x29f2f68: ret
    */
    xp2::unimplemented(0x29f2f50);
}

} // namespace xp2::GameCore::Game::History
