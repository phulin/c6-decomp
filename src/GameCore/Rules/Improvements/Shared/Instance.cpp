#include "GameCore/Rules/Improvements/Shared/Instance.hpp"

namespace GameCore::Rules::Improvements::Shared {

// XP2 pending 0x26ae680
Instance::Instance() {
    /* XP2 assembly
    0x26ae680: ret
    */
    xp2::unimplemented(0x26ae680);
}

} // namespace GameCore::Rules::Improvements::Shared
