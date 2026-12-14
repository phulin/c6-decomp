#include "xp2/GameCore/Game/PlayerRandomDamageArray.hpp"

namespace xp2::GameCore::Game {

// XP2 pending 0x2974b50
PlayerRandomDamageArray::~PlayerRandomDamageArray() {
    /* XP2 assembly
    0x2974b50: add    rdi,0x1300
    0x2974b57: jmp    1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x2974b50);
}

} // namespace xp2::GameCore::Game
