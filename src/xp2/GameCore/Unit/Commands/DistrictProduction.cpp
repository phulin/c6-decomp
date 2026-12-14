#include "xp2/GameCore/Unit/Commands/DistrictProduction.hpp"

namespace xp2::GameCore::Unit::Commands {

// XP2 pending 0x2d805f0
DistrictProduction::~DistrictProduction() {
    /* XP2 assembly
    0x2d805f0: push   rbx
    0x2d805f1: mov    rbx,rdi
    0x2d805f4: call   1f0bb30 <GameCore::Unit::Commands::BaseHandler::~BaseHandler()@plt>
    0x2d805f9: mov    rdi,rbx
    0x2d805fc: pop    rbx
    0x2d805fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d805f0);
}

} // namespace xp2::GameCore::Unit::Commands
