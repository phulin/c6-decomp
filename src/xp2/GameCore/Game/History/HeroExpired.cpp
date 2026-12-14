#include "xp2/GameCore/Game/History/HeroExpired.hpp"

namespace xp2::GameCore::Game::History {

// XP2 pending 0x29ed530
HeroExpired::~HeroExpired() {
    /* XP2 assembly
    0x29ed530: push   rbx
    0x29ed531: mov    rbx,rdi
    0x29ed534: call   1e5dd20 <GameCore::Game::History::IHistoricMomentDispatcher::~IHistoricMomentDispatcher()@plt>
    0x29ed539: mov    rdi,rbx
    0x29ed53c: pop    rbx
    0x29ed53d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x29ed530);
}

// XP2 pending 0x29ee900
HeroExpired::HeroExpired() {
    /* XP2 assembly
    0x29ee900: push   rbx
    0x29ee901: mov    rbx,rdi
    0x29ee904: call   1f5ca10 <GameCore::Game::History::IHistoricMomentDispatcher::IHistoricMomentDispatcher()@plt>
    0x29ee909: mov    rax,QWORD PTR [rip+0x1123328]        # 3b11c38 <vtable for GameCore::Game::History::HeroExpired+0x41880>
    0x29ee910: add    rax,0x10
    0x29ee914: mov    QWORD PTR [rbx],rax
    0x29ee917: pop    rbx
    0x29ee918: ret
    */
    xp2::unimplemented(0x29ee900);
}

} // namespace xp2::GameCore::Game::History
