#include "GameCore/Game/Capabilities/Functions.hpp"
#include "GameCore/Game/Capabilities/Manager.hpp"

namespace GameCore::Game::Capabilities {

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

// Linux XP2 RVA 0x2965930
bool HasInstance() {
    return Manager::HasInstance();
}

} // namespace GameCore::Game::Capabilities
