#include "xp2/GameCore/Unit/Operations/SpyBaseHandler.hpp"

namespace xp2::GameCore::Unit::Operations {

// XP2 pending 0x2dadb20
SpyBaseHandler::~SpyBaseHandler() {
    /* XP2 assembly
    0x2dadb20: ud2
    */
    xp2::unimplemented(0x2dadb20);
}

} // namespace xp2::GameCore::Unit::Operations
