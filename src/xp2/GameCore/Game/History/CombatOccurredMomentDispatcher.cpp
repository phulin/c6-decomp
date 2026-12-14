#include "xp2/GameCore/Game/History/CombatOccurredMomentDispatcher.hpp"

namespace xp2::GameCore::Game::History {

// XP2 pending 0x29ed6b0
CombatOccurredMomentDispatcher::~CombatOccurredMomentDispatcher() {
    /* XP2 assembly
    0x29ed6b0: push   rbx
    0x29ed6b1: mov    rbx,rdi
    0x29ed6b4: call   1e5dd20 <GameCore::Game::History::IHistoricMomentDispatcher::~IHistoricMomentDispatcher()@plt>
    0x29ed6b9: mov    rdi,rbx
    0x29ed6bc: pop    rbx
    0x29ed6bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x29ed6b0);
}

// XP2 pending 0x29f1050
CombatOccurredMomentDispatcher::CombatOccurredMomentDispatcher() {
    /* XP2 assembly
    0x29f1050: push   rbx
    0x29f1051: mov    rbx,rdi
    0x29f1054: call   1f5ca10 <GameCore::Game::History::IHistoricMomentDispatcher::IHistoricMomentDispatcher()@plt>
    0x29f1059: mov    rax,QWORD PTR [rip+0x112b2a0]        # 3b1c300 <vtable for GameCore::Game::History::CombatOccurredMomentDispatcher+0x4bb88>
    0x29f1060: add    rax,0x10
    0x29f1064: mov    QWORD PTR [rbx],rax
    0x29f1067: pop    rbx
    0x29f1068: ret
    */
    xp2::unimplemented(0x29f1050);
}

} // namespace xp2::GameCore::Game::History
