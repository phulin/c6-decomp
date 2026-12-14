#include "xp2/GameCore/Unit/Commands/ExitFormation.hpp"

namespace xp2::GameCore::Unit::Commands {

// XP2 pending 0x2d83400
ExitFormation::~ExitFormation() {
    /* XP2 assembly
    0x2d83400: push   rbx
    0x2d83401: mov    rbx,rdi
    0x2d83404: call   1f0bb30 <GameCore::Unit::Commands::BaseHandler::~BaseHandler()@plt>
    0x2d83409: mov    rdi,rbx
    0x2d8340c: pop    rbx
    0x2d8340d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d83400);
}

} // namespace xp2::GameCore::Unit::Commands
