#include "xp2/GameCore/Game/History/TradingPostChangedDispatcher.hpp"

namespace xp2::GameCore::Game::History {

// XP2 pending 0x29ed910
TradingPostChangedDispatcher::~TradingPostChangedDispatcher() {
    /* XP2 assembly
    0x29ed910: push   rbx
    0x29ed911: mov    rbx,rdi
    0x29ed914: call   1e5dd20 <GameCore::Game::History::IHistoricMomentDispatcher::~IHistoricMomentDispatcher()@plt>
    0x29ed919: mov    rdi,rbx
    0x29ed91c: pop    rbx
    0x29ed91d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x29ed910);
}

// XP2 pending 0x29f39f0
TradingPostChangedDispatcher::TradingPostChangedDispatcher() {
    /* XP2 assembly
    0x29f39f0: push   rbx
    0x29f39f1: mov    rbx,rdi
    0x29f39f4: call   1f5ca10 <GameCore::Game::History::IHistoricMomentDispatcher::IHistoricMomentDispatcher()@plt>
    0x29f39f9: mov    rax,QWORD PTR [rip+0x1113498]        # 3b06e98 <vtable for GameCore::Game::History::TradingPostChangedDispatcher+0x36180>
    0x29f3a00: add    rax,0x10
    0x29f3a04: mov    QWORD PTR [rbx],rax
    0x29f3a07: pop    rbx
    0x29f3a08: ret
    */
    xp2::unimplemented(0x29f39f0);
}

} // namespace xp2::GameCore::Game::History
