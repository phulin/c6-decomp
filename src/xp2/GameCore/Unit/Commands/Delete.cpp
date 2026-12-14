#include "xp2/GameCore/Unit/Commands/Delete.hpp"

namespace xp2::GameCore::Unit::Commands {

// XP2 pending 0x2d7fc80
Delete::~Delete() {
    /* XP2 assembly
    0x2d7fc80: push   rbx
    0x2d7fc81: mov    rbx,rdi
    0x2d7fc84: call   1f0bb30 <GameCore::Unit::Commands::BaseHandler::~BaseHandler()@plt>
    0x2d7fc89: mov    rdi,rbx
    0x2d7fc8c: pop    rbx
    0x2d7fc8d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d7fc80);
}

} // namespace xp2::GameCore::Unit::Commands
