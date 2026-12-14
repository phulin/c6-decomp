#include "xp2/GameCore/Unit/Operations/PlantForest.hpp"

namespace xp2::GameCore::Unit::Operations {

// XP2 pending 0x2da6690
PlantForest::~PlantForest() {
    /* XP2 assembly
    0x2da6690: push   rbx
    0x2da6691: mov    rbx,rdi
    0x2da6694: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2da6699: mov    rdi,rbx
    0x2da669c: pop    rbx
    0x2da669d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2da6690);
}

} // namespace xp2::GameCore::Unit::Operations
