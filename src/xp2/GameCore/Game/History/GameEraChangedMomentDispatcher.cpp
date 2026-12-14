#include "xp2/GameCore/Game/History/GameEraChangedMomentDispatcher.hpp"

namespace xp2::GameCore::Game::History {

// XP2 pending 0x29ed750
GameEraChangedMomentDispatcher::~GameEraChangedMomentDispatcher() {
    /* XP2 assembly
    0x29ed750: push   rbx
    0x29ed751: mov    rbx,rdi
    0x29ed754: call   1e5dd20 <GameCore::Game::History::IHistoricMomentDispatcher::~IHistoricMomentDispatcher()@plt>
    0x29ed759: mov    rdi,rbx
    0x29ed75c: pop    rbx
    0x29ed75d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x29ed750);
}

// XP2 pending 0x29f1b40
GameEraChangedMomentDispatcher::GameEraChangedMomentDispatcher() {
    /* XP2 assembly
    0x29f1b40: push   rbx
    0x29f1b41: mov    rbx,rdi
    0x29f1b44: call   1f5ca10 <GameCore::Game::History::IHistoricMomentDispatcher::IHistoricMomentDispatcher()@plt>
    0x29f1b49: mov    rax,QWORD PTR [rip+0x112e4d8]        # 3b20028 <vtable for GameCore::Game::History::GameEraChangedMomentDispatcher+0x4f720>
    0x29f1b50: add    rax,0x10
    0x29f1b54: mov    QWORD PTR [rbx],rax
    0x29f1b57: pop    rbx
    0x29f1b58: ret
    */
    xp2::unimplemented(0x29f1b40);
}

} // namespace xp2::GameCore::Game::History
