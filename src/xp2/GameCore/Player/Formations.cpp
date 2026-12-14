#include "xp2/GameCore/Player/Formations.hpp"

namespace xp2::GameCore::Player {

// XP2 pending 0x2b04de0
Formations::~Formations() {
    /* XP2 assembly
    0x2b04de0: add    rdi,0x8
    0x2b04de4: jmp    1f4fbb0 <RecycledIDContainer<GameCore::Formation::Instance, 8u, 16u>::~RecycledIDContainer()@plt>
    */
    xp2::unimplemented(0x2b04de0);
}

} // namespace xp2::GameCore::Player
