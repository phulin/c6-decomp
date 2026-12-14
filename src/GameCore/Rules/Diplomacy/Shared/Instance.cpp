#include "GameCore/Rules/Diplomacy/Shared/Instance.hpp"

namespace GameCore::Rules::Diplomacy::Shared {

// XP2 pending 0x26ad540
Instance::Instance() {
    /* XP2 assembly
    0x26ad540: ret
    */
    xp2::unimplemented(0x26ad540);
}

} // namespace GameCore::Rules::Diplomacy::Shared
