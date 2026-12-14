#include "xp2/GameCore/Unit/Operations/SkipTurn.hpp"

namespace xp2::GameCore::Unit::Operations {

// XP2 pending 0x2daca60
SkipTurn::~SkipTurn() {
    /* XP2 assembly
    0x2daca60: push   rbx
    0x2daca61: mov    rbx,rdi
    0x2daca64: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2daca69: mov    rdi,rbx
    0x2daca6c: pop    rbx
    0x2daca6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2daca60);
}

} // namespace xp2::GameCore::Unit::Operations
