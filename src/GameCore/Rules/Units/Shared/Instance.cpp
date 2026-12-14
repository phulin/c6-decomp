#include "GameCore/Rules/Units/Shared/Instance.hpp"

namespace GameCore::Rules::Units::Shared {

// XP2 pending 0x26ae910
Instance::Instance() {
    /* XP2 assembly
    0x26ae910: ret
    */
    xp2::unimplemented(0x26ae910);
}

} // namespace GameCore::Rules::Units::Shared
