#include "xp2/GameCore/Game/History/ImprovementConstructedMomentDispatcher.hpp"

namespace xp2::GameCore::Game::History {

// XP2 pending 0x29ed7f0
ImprovementConstructedMomentDispatcher::~ImprovementConstructedMomentDispatcher() {
    /* XP2 assembly
    0x29ed7f0: push   rbx
    0x29ed7f1: mov    rbx,rdi
    0x29ed7f4: call   1e5dd20 <GameCore::Game::History::IHistoricMomentDispatcher::~IHistoricMomentDispatcher()@plt>
    0x29ed7f9: mov    rdi,rbx
    0x29ed7fc: pop    rbx
    0x29ed7fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x29ed7f0);
}

// XP2 pending 0x29f23e0
ImprovementConstructedMomentDispatcher::ImprovementConstructedMomentDispatcher() {
    /* XP2 assembly
    0x29f23e0: push   rbx
    0x29f23e1: mov    rbx,rdi
    0x29f23e4: call   1f5ca10 <GameCore::Game::History::IHistoricMomentDispatcher::IHistoricMomentDispatcher()@plt>
    0x29f23e9: mov    rax,QWORD PTR [rip+0x111fb40]        # 3b11f30 <vtable for GameCore::Game::History::ImprovementConstructedMomentDispatcher+0x414e8>
    0x29f23f0: add    rax,0x10
    0x29f23f4: mov    QWORD PTR [rbx],rax
    0x29f23f7: pop    rbx
    0x29f23f8: ret
    */
    xp2::unimplemented(0x29f23e0);
}

} // namespace xp2::GameCore::Game::History
