#include "xp2/GameCore/Unit/Operations/Alert.hpp"

namespace xp2::GameCore::Unit::Operations {

// XP2 pending 0x2d95cf0
Alert::~Alert() {
    /* XP2 assembly
    0x2d95cf0: push   rbx
    0x2d95cf1: mov    rbx,rdi
    0x2d95cf4: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2d95cf9: mov    rdi,rbx
    0x2d95cfc: pop    rbx
    0x2d95cfd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d95cf0);
}

} // namespace xp2::GameCore::Unit::Operations
