#include "xp2/GameCore/XP2/Map/Instance.hpp"

namespace xp2::GameCore::XP2::Map {

// XP2 pending 0x2d7b7c0
Instance::~Instance() {
    /* XP2 assembly
    0x2d7b7c0: push   rbx
    0x2d7b7c1: mov    rbx,rdi
    0x2d7b7c4: call   1e02a30 <GameCore::Map::Instance::~Instance()@plt>
    0x2d7b7c9: mov    rdi,rbx
    0x2d7b7cc: pop    rbx
    0x2d7b7cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d7b7c0);
}

} // namespace xp2::GameCore::XP2::Map
