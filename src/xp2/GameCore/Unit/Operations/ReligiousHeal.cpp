#include "xp2/GameCore/Unit/Operations/ReligiousHeal.hpp"

namespace xp2::GameCore::Unit::Operations {

// XP2 pending 0x2da8ab0
ReligiousHeal::~ReligiousHeal() {
    /* XP2 assembly
    0x2da8ab0: push   rbx
    0x2da8ab1: mov    rbx,rdi
    0x2da8ab4: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2da8ab9: mov    rdi,rbx
    0x2da8abc: pop    rbx
    0x2da8abd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2da8ab0);
}

} // namespace xp2::GameCore::Unit::Operations
