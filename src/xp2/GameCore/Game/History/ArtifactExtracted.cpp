#include "xp2/GameCore/Game/History/ArtifactExtracted.hpp"

namespace xp2::GameCore::Game::History {

// XP2 pending 0x29ed570
ArtifactExtracted::~ArtifactExtracted() {
    /* XP2 assembly
    0x29ed570: push   rbx
    0x29ed571: mov    rbx,rdi
    0x29ed574: call   1e5dd20 <GameCore::Game::History::IHistoricMomentDispatcher::~IHistoricMomentDispatcher()@plt>
    0x29ed579: mov    rdi,rbx
    0x29ed57c: pop    rbx
    0x29ed57d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x29ed570);
}

// XP2 pending 0x29eeed0
ArtifactExtracted::ArtifactExtracted() {
    /* XP2 assembly
    0x29eeed0: push   rbx
    0x29eeed1: mov    rbx,rdi
    0x29eeed4: call   1f5ca10 <GameCore::Game::History::IHistoricMomentDispatcher::IHistoricMomentDispatcher()@plt>
    0x29eeed9: mov    rax,QWORD PTR [rip+0x1128da8]        # 3b17c88 <vtable for GameCore::Game::History::ArtifactExtracted+0x47830>
    0x29eeee0: add    rax,0x10
    0x29eeee4: mov    QWORD PTR [rbx],rax
    0x29eeee7: pop    rbx
    0x29eeee8: ret
    */
    xp2::unimplemented(0x29eeed0);
}

} // namespace xp2::GameCore::Game::History
