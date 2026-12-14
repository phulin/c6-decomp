#include "GameCore/Rules/Movement/Shared/Instance.hpp"

namespace GameCore::Rules::Movement::Shared {

// XP2 pending 0x26ae690
Instance::Instance() {
    /* XP2 assembly
    0x26ae690: ret
    */
    xp2::unimplemented(0x26ae690);
}

} // namespace GameCore::Rules::Movement::Shared
