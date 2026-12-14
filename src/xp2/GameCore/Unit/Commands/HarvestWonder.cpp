#include "xp2/GameCore/Unit/Commands/HarvestWonder.hpp"

namespace xp2::GameCore::Unit::Commands {

// XP2 pending 0x2d83920
HarvestWonder::~HarvestWonder() {
    /* XP2 assembly
    0x2d83920: push   rbx
    0x2d83921: mov    rbx,rdi
    0x2d83924: call   1f0bb30 <GameCore::Unit::Commands::BaseHandler::~BaseHandler()@plt>
    0x2d83929: mov    rdi,rbx
    0x2d8392c: pop    rbx
    0x2d8392d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d83920);
}

} // namespace xp2::GameCore::Unit::Commands
