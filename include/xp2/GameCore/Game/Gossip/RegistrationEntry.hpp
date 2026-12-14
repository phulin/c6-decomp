#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Game::Gossip {

class RegistrationEntry {
public:
    // XP2 declaration 0x29b3720
    RegistrationEntry(GameCore::Game::Gossip::CreateFunc * pCreate, GameCore::Game::Gossip::SubscribeToSignalsFunc * pSubscribe, GameCore::Game::Gossip::UnsubscribeFromSignalsFunc * pUnsubscribe);
    // XP2 declaration 0x29b5980
    RegistrationEntry();
private:
    GameCore::Game::Gossip::CreateFunc * m_pCreate;  // 0x0
    GameCore::Game::Gossip::SubscribeToSignalsFunc * m_pSubscribe;  // 0x8
    GameCore::Game::Gossip::UnsubscribeFromSignalsFunc * m_pUnsubscribe;  // 0x10
};

} // namespace xp2::GameCore::Game::Gossip
