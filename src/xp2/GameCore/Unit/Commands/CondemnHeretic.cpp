#include "xp2/GameCore/Unit/Commands/CondemnHeretic.hpp"

namespace xp2::GameCore::Unit::Commands {

// XP2 pending 0x2d7f970
CondemnHeretic::~CondemnHeretic() {
    /* XP2 assembly
    0x2d7f970: push   rbx
    0x2d7f971: mov    rbx,rdi
    0x2d7f974: call   1f0bb30 <GameCore::Unit::Commands::BaseHandler::~BaseHandler()@plt>
    0x2d7f979: mov    rdi,rbx
    0x2d7f97c: pop    rbx
    0x2d7f97d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d7f970);
}

} // namespace xp2::GameCore::Unit::Commands
