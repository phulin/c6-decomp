#include "xp2/GameCore/Unit/Commands/Unlevy.hpp"

namespace xp2::GameCore::Unit::Commands {

// XP2 pending 0x2d91790
Unlevy::~Unlevy() {
    /* XP2 assembly
    0x2d91790: push   rbx
    0x2d91791: mov    rbx,rdi
    0x2d91794: call   1f0bb30 <GameCore::Unit::Commands::BaseHandler::~BaseHandler()@plt>
    0x2d91799: mov    rdi,rbx
    0x2d9179c: pop    rbx
    0x2d9179d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d91790);
}

} // namespace xp2::GameCore::Unit::Commands
