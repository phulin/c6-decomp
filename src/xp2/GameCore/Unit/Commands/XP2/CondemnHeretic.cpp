#include "xp2/GameCore/Unit/Commands/XP2/CondemnHeretic.hpp"

namespace xp2::GameCore::Unit::Commands::XP2 {

// XP2 pending 0x2d930e0
CondemnHeretic::~CondemnHeretic() {
    /* XP2 assembly
    0x2d930e0: push   rbx
    0x2d930e1: mov    rbx,rdi
    0x2d930e4: call   1f0bb30 <GameCore::Unit::Commands::BaseHandler::~BaseHandler()@plt>
    0x2d930e9: mov    rdi,rbx
    0x2d930ec: pop    rbx
    0x2d930ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d930e0);
}

} // namespace xp2::GameCore::Unit::Commands::XP2
