#pragma once

#if 0 // XP2 scaffold
// GameCore::Game::Gossip::RegistrationEntry
namespace GameCore::Game::Gossip {
struct RegistrationEntry {
public:
    GameCore::Game::Gossip::CreateFunc * m_pCreate;  // offset 0x0
    GameCore::Game::Gossip::SubscribeToSignalsFunc * m_pSubscribe;  // offset 0x8
    GameCore::Game::Gossip::UnsubscribeFromSignalsFunc * m_pUnsubscribe;  // offset 0x10
    // XP2 declaration 0x29b5980
    RegistrationEntry();
    // XP2 declaration 0x29b3720
    RegistrationEntry(GameCore::Game::Gossip::CreateFunc * pCreate, GameCore::Game::Gossip::SubscribeToSignalsFunc * pSubscribe, GameCore::Game::Gossip::UnsubscribeFromSignalsFunc * pUnsubscribe);
};
}
#endif // XP2 scaffold
