#include "xp2/GameCore/Game/History/CityPowerGeneratedFromResource.hpp"

namespace xp2::GameCore::Game::History {

// XP2 pending 0x29ed630
CityPowerGeneratedFromResource::~CityPowerGeneratedFromResource() {
    /* XP2 assembly
    0x29ed630: push   rbx
    0x29ed631: mov    rbx,rdi
    0x29ed634: call   1e5dd20 <GameCore::Game::History::IHistoricMomentDispatcher::~IHistoricMomentDispatcher()@plt>
    0x29ed639: mov    rdi,rbx
    0x29ed63c: pop    rbx
    0x29ed63d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x29ed630);
}

// XP2 pending 0x29f0450
CityPowerGeneratedFromResource::CityPowerGeneratedFromResource() {
    /* XP2 assembly
    0x29f0450: push   rbx
    0x29f0451: mov    rbx,rdi
    0x29f0454: call   1f5ca10 <GameCore::Game::History::IHistoricMomentDispatcher::IHistoricMomentDispatcher()@plt>
    0x29f0459: mov    rax,QWORD PTR [rip+0x111ea30]        # 3b0ee90 <vtable for GameCore::Game::History::CityPowerGeneratedFromResource+0x3e858>
    0x29f0460: add    rax,0x10
    0x29f0464: mov    QWORD PTR [rbx],rax
    0x29f0467: pop    rbx
    0x29f0468: ret
    */
    xp2::unimplemented(0x29f0450);
}

} // namespace xp2::GameCore::Game::History
