#include "xp2/GameCore/Unit/Operations/FoundReligion.hpp"

namespace xp2::GameCore::Unit::Operations {

// XP2 pending 0x2d9f010
FoundReligion::~FoundReligion() {
    /* XP2 assembly
    0x2d9f010: push   rbx
    0x2d9f011: mov    rbx,rdi
    0x2d9f014: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2d9f019: mov    rdi,rbx
    0x2d9f01c: pop    rbx
    0x2d9f01d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d9f010);
}

} // namespace xp2::GameCore::Unit::Operations
