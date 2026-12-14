#include "xp2/GameCore/Unit/Operations/Deploy.hpp"

namespace xp2::GameCore::Unit::Operations {

// XP2 pending 0x2d9c440
Deploy::~Deploy() {
    /* XP2 assembly
    0x2d9c440: push   rbx
    0x2d9c441: mov    rbx,rdi
    0x2d9c444: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2d9c449: mov    rdi,rbx
    0x2d9c44c: pop    rbx
    0x2d9c44d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d9c440);
}

} // namespace xp2::GameCore::Unit::Operations
