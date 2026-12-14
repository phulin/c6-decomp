#include "xp2/GameCore/Unit/Commands/FormCorps.hpp"

namespace xp2::GameCore::Unit::Commands {

// XP2 pending 0x2d82890
FormCorps::~FormCorps() {
    /* XP2 assembly
    0x2d82890: push   rbx
    0x2d82891: mov    rbx,rdi
    0x2d82894: call   1f0bb30 <GameCore::Unit::Commands::BaseHandler::~BaseHandler()@plt>
    0x2d82899: mov    rdi,rbx
    0x2d8289c: pop    rbx
    0x2d8289d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d82890);
}

} // namespace xp2::GameCore::Unit::Commands
