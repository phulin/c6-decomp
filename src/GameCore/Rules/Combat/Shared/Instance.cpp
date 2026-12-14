#include "GameCore/Rules/Combat/Shared/Instance.hpp"

namespace GameCore::Rules::Combat::Shared {

// XP2 pending 0x26ac700
Instance::Instance() {
    /* XP2 assembly
    0x26ac700: ret
    */
    xp2::unimplemented(0x26ac700);
}

} // namespace GameCore::Rules::Combat::Shared
