#include "xp2/GameCore/Unit/Operations/AutomateExplore.hpp"

namespace xp2::GameCore::Unit::Operations {

// XP2 pending 0x2d96450
AutomateExplore::~AutomateExplore() {
    /* XP2 assembly
    0x2d96450: push   rbx
    0x2d96451: mov    rbx,rdi
    0x2d96454: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2d96459: mov    rdi,rbx
    0x2d9645c: pop    rbx
    0x2d9645d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d96450);
}

} // namespace xp2::GameCore::Unit::Operations
