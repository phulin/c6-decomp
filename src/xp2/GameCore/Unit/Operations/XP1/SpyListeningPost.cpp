#include "xp2/GameCore/Unit/Operations/XP1/SpyListeningPost.hpp"

namespace xp2::GameCore::Unit::Operations::XP1 {

// XP2 pending 0x2dbe8b0
SpyListeningPost::~SpyListeningPost() {
    /* XP2 assembly
    0x2dbe8b0: push   rbx
    0x2dbe8b1: mov    rbx,rdi
    0x2dbe8b4: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2dbe8b9: mov    rdi,rbx
    0x2dbe8bc: pop    rbx
    0x2dbe8bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2dbe8b0);
}

} // namespace xp2::GameCore::Unit::Operations::XP1
