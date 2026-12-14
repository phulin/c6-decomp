#include "xp2/GameCore/Player/Operations/Request.hpp"

namespace xp2::GameCore::Player::Operations {

// XP2 pending 0x203b620
Request::~Request() {
    /* XP2 assembly
    0x203b620: add    rdi,0x8
    0x203b624: jmp    1fb89a0 <Data::TypedVariantVectorMap::~TypedVariantVectorMap()@plt>
    */
    xp2::unimplemented(0x203b620);
}

} // namespace xp2::GameCore::Player::Operations
