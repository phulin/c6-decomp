#include "xp2/GameCore/Unit/Operations/RemoveHeresy.hpp"

namespace xp2::GameCore::Unit::Operations {

// XP2 pending 0x2da9ce0
RemoveHeresy::~RemoveHeresy() {
    /* XP2 assembly
    0x2da9ce0: push   rbx
    0x2da9ce1: mov    rbx,rdi
    0x2da9ce4: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2da9ce9: mov    rdi,rbx
    0x2da9cec: pop    rbx
    0x2da9ced: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2da9ce0);
}

} // namespace xp2::GameCore::Unit::Operations
