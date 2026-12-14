#include "xp2/GameCore/Unit/Commands/ProjectProduction.hpp"

namespace xp2::GameCore::Unit::Commands {

// XP2 pending 0x2d8f8f0
ProjectProduction::~ProjectProduction() {
    /* XP2 assembly
    0x2d8f8f0: push   rbx
    0x2d8f8f1: mov    rbx,rdi
    0x2d8f8f4: call   1f0bb30 <GameCore::Unit::Commands::BaseHandler::~BaseHandler()@plt>
    0x2d8f8f9: mov    rdi,rbx
    0x2d8f8fc: pop    rbx
    0x2d8f8fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d8f8f0);
}

} // namespace xp2::GameCore::Unit::Commands
