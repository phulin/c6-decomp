#include "xp2/GameCore/Unit/Operations/PreOperationState.hpp"

namespace xp2::GameCore::Unit::Operations {

// XP2 pending 0x2da3390
PreOperationState::PreOperationState() {
    /* XP2 assembly
    0x2da3390: mov    QWORD PTR [rdi],0xffffffffffffffff
    0x2da3397: ret
    */
    xp2::unimplemented(0x2da3390);
}

} // namespace xp2::GameCore::Unit::Operations
