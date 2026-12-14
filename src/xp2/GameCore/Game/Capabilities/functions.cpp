#include "xp2/GameCore/Game/Capabilities/functions.hpp"

namespace xp2::GameCore::Game::Capabilities {

// XP2 pending 0x2965920
const GameCore::Game::Capabilities::Manager & GetInstance() {
    /* XP2 assembly
    0x2965920: push   rax
    0x2965921: call   1e3ea60 <GameCore::Game::Capabilities::Manager::Get()@plt>
    0x2965926: pop    rcx
    0x2965927: ret
    */
    xp2::unimplemented(0x2965920);
}

// XP2 pending 0x2965930
bool HasInstance() {
    /* XP2 assembly
    0x2965930: jmp    1e47e80 <GameCore::Game::Capabilities::Manager::HasInstance()@plt>
    */
    xp2::unimplemented(0x2965930);
}

} // namespace xp2::GameCore::Game::Capabilities
