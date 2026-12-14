#include "xp2/GameCore/Unit/Commands/Airlift.hpp"

namespace xp2::GameCore::Unit::Commands {

// XP2 pending 0x2d7e620
Airlift::~Airlift() {
    /* XP2 assembly
    0x2d7e620: push   rbx
    0x2d7e621: mov    rbx,rdi
    0x2d7e624: call   1f0bb30 <GameCore::Unit::Commands::BaseHandler::~BaseHandler()@plt>
    0x2d7e629: mov    rdi,rbx
    0x2d7e62c: pop    rbx
    0x2d7e62d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d7e620);
}

} // namespace xp2::GameCore::Unit::Commands
