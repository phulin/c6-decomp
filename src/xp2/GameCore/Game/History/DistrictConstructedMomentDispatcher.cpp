#include "xp2/GameCore/Game/History/DistrictConstructedMomentDispatcher.hpp"

namespace xp2::GameCore::Game::History {

// XP2 pending 0x29ed710
DistrictConstructedMomentDispatcher::~DistrictConstructedMomentDispatcher() {
    /* XP2 assembly
    0x29ed710: push   rbx
    0x29ed711: mov    rbx,rdi
    0x29ed714: call   1e5dd20 <GameCore::Game::History::IHistoricMomentDispatcher::~IHistoricMomentDispatcher()@plt>
    0x29ed719: mov    rdi,rbx
    0x29ed71c: pop    rbx
    0x29ed71d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x29ed710);
}

// XP2 pending 0x29f1780
DistrictConstructedMomentDispatcher::DistrictConstructedMomentDispatcher() {
    /* XP2 assembly
    0x29f1780: push   rbx
    0x29f1781: mov    rbx,rdi
    0x29f1784: call   1f5ca10 <GameCore::Game::History::IHistoricMomentDispatcher::IHistoricMomentDispatcher()@plt>
    0x29f1789: mov    rax,QWORD PTR [rip+0x1126d90]        # 3b18520 <vtable for GameCore::Game::History::DistrictConstructedMomentDispatcher+0x47cb8>
    0x29f1790: add    rax,0x10
    0x29f1794: mov    QWORD PTR [rbx],rax
    0x29f1797: pop    rbx
    0x29f1798: ret
    */
    xp2::unimplemented(0x29f1780);
}

} // namespace xp2::GameCore::Game::History
