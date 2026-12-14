#include "xp2/GameCore/Configuration/Map/functions.hpp"

namespace xp2::GameCore::Configuration::Map {

// XP2 pending 0x28eaa40
GameCore::Configuration::Map::Instance & EditInstance() {
    /* XP2 assembly
    0x28eaa40: push   rax
    0x28eaa41: call   1f4b360 <GameCore::Context::Globals::EditConfiguration()@plt>
    0x28eaa46: mov    rdi,rax
    0x28eaa49: call   1ecb360 <GameCore::Configuration::Game::Instance::EditMapConfiguration()@plt>
    0x28eaa4e: pop    rcx
    0x28eaa4f: ret
    */
    xp2::unimplemented(0x28eaa40);
}

} // namespace xp2::GameCore::Configuration::Map
