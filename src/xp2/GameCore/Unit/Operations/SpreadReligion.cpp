#include "xp2/GameCore/Unit/Operations/SpreadReligion.hpp"

namespace xp2::GameCore::Unit::Operations {

// XP2 pending 0x2dadae0
SpreadReligion::~SpreadReligion() {
    /* XP2 assembly
    0x2dadae0: push   rbx
    0x2dadae1: mov    rbx,rdi
    0x2dadae4: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2dadae9: mov    rdi,rbx
    0x2dadaec: pop    rbx
    0x2dadaed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2dadae0);
}

} // namespace xp2::GameCore::Unit::Operations
