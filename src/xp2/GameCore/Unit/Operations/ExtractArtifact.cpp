#include "xp2/GameCore/Unit/Operations/ExtractArtifact.hpp"

namespace xp2::GameCore::Unit::Operations {

// XP2 pending 0x2d9dd40
ExtractArtifact::~ExtractArtifact() {
    /* XP2 assembly
    0x2d9dd40: push   rbx
    0x2d9dd41: mov    rbx,rdi
    0x2d9dd44: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2d9dd49: mov    rdi,rbx
    0x2d9dd4c: pop    rbx
    0x2d9dd4d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d9dd40);
}

} // namespace xp2::GameCore::Unit::Operations
