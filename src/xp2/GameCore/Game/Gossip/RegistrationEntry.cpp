#include "xp2/GameCore/Game/Gossip/RegistrationEntry.hpp"

namespace xp2::GameCore::Game::Gossip {

// XP2 pending 0x29b3720
RegistrationEntry::RegistrationEntry(GameCore::Game::Gossip::CreateFunc * pCreate, GameCore::Game::Gossip::SubscribeToSignalsFunc * pSubscribe, GameCore::Game::Gossip::UnsubscribeFromSignalsFunc * pUnsubscribe) {
    /* XP2 assembly
    0x29b3720: mov    QWORD PTR [rdi],rsi
    0x29b3723: mov    QWORD PTR [rdi+0x8],rdx
    0x29b3727: mov    QWORD PTR [rdi+0x10],rcx
    0x29b372b: ret
    */
    xp2::unimplemented(0x29b3720);
}

// XP2 pending 0x29b5980
RegistrationEntry::RegistrationEntry() {
    /* XP2 assembly
    0x29b5980: ret
    */
    xp2::unimplemented(0x29b5980);
}

} // namespace xp2::GameCore::Game::Gossip
