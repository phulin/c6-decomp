#include "xp2/GameCore/Game/Capabilities/PlayerAllowances.hpp"

namespace xp2::GameCore::Game::Capabilities {

// XP2 pending 0x290df70
PlayerAllowances::~PlayerAllowances() {
    /* XP2 assembly
    0x290df70: jmp    1e1e840 <std::__1::__vector_base<GameCore::AllowanceTypes, std::__1::allocator<GameCore::AllowanceTypes> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x290df70);
}

} // namespace xp2::GameCore::Game::Capabilities
