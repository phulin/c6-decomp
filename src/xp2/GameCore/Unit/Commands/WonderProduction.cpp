#include "xp2/GameCore/Unit/Commands/WonderProduction.hpp"

namespace xp2::GameCore::Unit::Commands {

// XP2 pending 0x2d92750
WonderProduction::~WonderProduction() {
    /* XP2 assembly
    0x2d92750: push   rbx
    0x2d92751: mov    rbx,rdi
    0x2d92754: call   1f0bb30 <GameCore::Unit::Commands::BaseHandler::~BaseHandler()@plt>
    0x2d92759: mov    rdi,rbx
    0x2d9275c: pop    rbx
    0x2d9275d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d92750);
}

} // namespace xp2::GameCore::Unit::Commands
