#include "xp2/GameCore/Unit/Operations/SwapUnits.hpp"

namespace xp2::GameCore::Unit::Operations {

// XP2 pending 0x2db7e90
SwapUnits::~SwapUnits() {
    /* XP2 assembly
    0x2db7e90: push   rbx
    0x2db7e91: mov    rbx,rdi
    0x2db7e94: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2db7e99: mov    rdi,rbx
    0x2db7e9c: pop    rbx
    0x2db7e9d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2db7e90);
}

} // namespace xp2::GameCore::Unit::Operations
