#include "xp2/GameCore/Game/History/Manager.hpp"

namespace xp2::GameCore::Game::History {

// XP2 pending 0x29dbb70
Manager::~Manager() {
    /* XP2 assembly
    0x29dbb70: push   rbx
    0x29dbb71: mov    rbx,rdi
    0x29dbb74: call   1f9b3d0 <GameCore::Game::History::Manager::~Manager()@plt>
    0x29dbb79: mov    rdi,rbx
    0x29dbb7c: pop    rbx
    0x29dbb7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x29dbb70);
}

} // namespace xp2::GameCore::Game::History
