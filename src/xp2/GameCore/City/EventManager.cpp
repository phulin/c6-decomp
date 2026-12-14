#include "xp2/GameCore/City/EventManager.hpp"

namespace xp2::GameCore::City {

// XP2 pending 0x28870a0
EventManager::EventManager() {
    /* XP2 assembly
    0x28870a0: add    rdi,0x8
    0x28870a4: jmp    1e7c580 <GameCore::Message::Handle::Handle()@plt>
    */
    xp2::unimplemented(0x28870a0);
}

} // namespace xp2::GameCore::City
