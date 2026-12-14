#include "xp2/GameCore/Unit/Operations/WaitFor.hpp"

namespace xp2::GameCore::Unit::Operations {

// XP2 pending 0x2dba4a0
WaitFor::~WaitFor() {
    /* XP2 assembly
    0x2dba4a0: push   rbx
    0x2dba4a1: mov    rbx,rdi
    0x2dba4a4: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2dba4a9: mov    rdi,rbx
    0x2dba4ac: pop    rbx
    0x2dba4ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2dba4a0);
}

} // namespace xp2::GameCore::Unit::Operations
