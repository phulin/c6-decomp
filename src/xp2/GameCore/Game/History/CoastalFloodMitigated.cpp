#include "xp2/GameCore/Game/History/CoastalFloodMitigated.hpp"

namespace xp2::GameCore::Game::History {

// XP2 pending 0x29ed690
CoastalFloodMitigated::~CoastalFloodMitigated() {
    /* XP2 assembly
    0x29ed690: push   rbx
    0x29ed691: mov    rbx,rdi
    0x29ed694: call   1e5dd20 <GameCore::Game::History::IHistoricMomentDispatcher::~IHistoricMomentDispatcher()@plt>
    0x29ed699: mov    rdi,rbx
    0x29ed69c: pop    rbx
    0x29ed69d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x29ed690);
}

// XP2 pending 0x29f0c90
CoastalFloodMitigated::CoastalFloodMitigated() {
    /* XP2 assembly
    0x29f0c90: push   rbx
    0x29f0c91: mov    rbx,rdi
    0x29f0c94: call   1f5ca10 <GameCore::Game::History::IHistoricMomentDispatcher::IHistoricMomentDispatcher()@plt>
    0x29f0c99: mov    rax,QWORD PTR [rip+0x1129108]        # 3b19da8 <vtable for GameCore::Game::History::CoastalFloodMitigated+0x49680>
    0x29f0ca0: add    rax,0x10
    0x29f0ca4: mov    QWORD PTR [rbx],rax
    0x29f0ca7: pop    rbx
    0x29f0ca8: ret
    */
    xp2::unimplemented(0x29f0c90);
}

} // namespace xp2::GameCore::Game::History
