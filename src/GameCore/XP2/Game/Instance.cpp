#include "GameCore/XP2/Game/Instance.hpp"
#include "XP2/Types.hpp"

namespace GameCore::XP2::Game {

// XP2 pending 0x2d787c0
void Instance::Destruct() {
    /* XP2 assembly
    0x2d787c0: push   rbx
    0x2d787c1: mov    rbx,rdi
    0x2d787c4: call   1e31f30 <GameCore::Game::Instance::~Instance()@plt>
    0x2d787c9: mov    rdi,rbx
    0x2d787cc: pop    rbx
    0x2d787cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2d787c0);
}

} // namespace GameCore::XP2::Game
