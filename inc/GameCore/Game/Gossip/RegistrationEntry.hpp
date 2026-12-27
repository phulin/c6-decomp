#pragma once

#include "Libraries.hpp"

#include "GameCore/Game/Gossip/CreateFunc.hpp"
#include "GameCore/Game/Gossip/SubscribeToSignalsFunc.hpp"
#include "GameCore/Game/Gossip/UnsubscribeFromSignalsFunc.hpp"

namespace GameCore::Game::Gossip {

struct RegistrationEntry {
    GameCore::Game::Gossip::CreateFunc * m_pCreate;
    GameCore::Game::Gossip::SubscribeToSignalsFunc * m_pSubscribe;
    GameCore::Game::Gossip::UnsubscribeFromSignalsFunc * m_pUnsubscribe;
    // XP2 declaration 0x29b5980
    RegistrationEntry() = default;
    // XP2 declaration 0x29b3720
    RegistrationEntry(GameCore::Game::Gossip::CreateFunc * pCreate, GameCore::Game::Gossip::SubscribeToSignalsFunc * pSubscribe, GameCore::Game::Gossip::UnsubscribeFromSignalsFunc * pUnsubscribe);
};

} // namespace GameCore::Game::Gossip
