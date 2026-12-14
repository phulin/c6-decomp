#include "xp2/GameCore/Game/History/RiverFloodMitigated.hpp"

namespace xp2::GameCore::Game::History {

// XP2 pending 0x29ed8b0
RiverFloodMitigated::~RiverFloodMitigated() {
    /* XP2 assembly
    0x29ed8b0: push   rbx
    0x29ed8b1: mov    rbx,rdi
    0x29ed8b4: call   1e5dd20 <GameCore::Game::History::IHistoricMomentDispatcher::~IHistoricMomentDispatcher()@plt>
    0x29ed8b9: mov    rdi,rbx
    0x29ed8bc: pop    rbx
    0x29ed8bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x29ed8b0);
}

// XP2 pending 0x29f31c0
RiverFloodMitigated::RiverFloodMitigated() {
    /* XP2 assembly
    0x29f31c0: push   rbx
    0x29f31c1: mov    rbx,rdi
    0x29f31c4: call   1f5ca10 <GameCore::Game::History::IHistoricMomentDispatcher::IHistoricMomentDispatcher()@plt>
    0x29f31c9: mov    rax,QWORD PTR [rip+0x1129840]        # 3b1ca10 <vtable for GameCore::Game::History::RiverFloodMitigated+0x4bde8>
    0x29f31d0: add    rax,0x10
    0x29f31d4: mov    QWORD PTR [rbx],rax
    0x29f31d7: pop    rbx
    0x29f31d8: ret
    */
    xp2::unimplemented(0x29f31c0);
}

} // namespace xp2::GameCore::Game::History
