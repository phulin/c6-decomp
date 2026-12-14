#include "xp2/GameCore/Game/History/CityPopulationChangedMomentDispatcher.hpp"

namespace xp2::GameCore::Game::History {

// XP2 pending 0x29ed610
CityPopulationChangedMomentDispatcher::~CityPopulationChangedMomentDispatcher() {
    /* XP2 assembly
    0x29ed610: push   rbx
    0x29ed611: mov    rbx,rdi
    0x29ed614: call   1e5dd20 <GameCore::Game::History::IHistoricMomentDispatcher::~IHistoricMomentDispatcher()@plt>
    0x29ed619: mov    rdi,rbx
    0x29ed61c: pop    rbx
    0x29ed61d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x29ed610);
}

// XP2 pending 0x29f01e0
CityPopulationChangedMomentDispatcher::CityPopulationChangedMomentDispatcher() {
    /* XP2 assembly
    0x29f01e0: push   rbx
    0x29f01e1: mov    rbx,rdi
    0x29f01e4: call   1f5ca10 <GameCore::Game::History::IHistoricMomentDispatcher::IHistoricMomentDispatcher()@plt>
    0x29f01e9: mov    rax,QWORD PTR [rip+0x1124d28]        # 3b14f18 <vtable for GameCore::Game::History::CityPopulationChangedMomentDispatcher+0x44930>
    0x29f01f0: add    rax,0x10
    0x29f01f4: mov    QWORD PTR [rbx],rax
    0x29f01f7: pop    rbx
    0x29f01f8: ret
    */
    xp2::unimplemented(0x29f01e0);
}

} // namespace xp2::GameCore::Game::History
