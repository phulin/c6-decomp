#include "xp2/GameCore/Unit/Operations/XP2/RemoveImprovement.hpp"

namespace xp2::GameCore::Unit::Operations::XP2 {

// XP2 pending 0x2dc7b40
RemoveImprovement::~RemoveImprovement() {
    /* XP2 assembly
    0x2dc7b40: push   rbx
    0x2dc7b41: mov    rbx,rdi
    0x2dc7b44: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2dc7b49: mov    rdi,rbx
    0x2dc7b4c: pop    rbx
    0x2dc7b4d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2dc7b40);
}

} // namespace xp2::GameCore::Unit::Operations::XP2
