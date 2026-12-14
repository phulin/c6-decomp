#include "GameCore/Rules/Appeal/Shared/Instance.hpp"

namespace GameCore::Rules::Appeal::Shared {

// XP2 pending 0x26ac020
Instance::Instance() {
    /* XP2 assembly
    0x26ac020: ret
    */
    xp2::unimplemented(0x26ac020);
}

} // namespace GameCore::Rules::Appeal::Shared
