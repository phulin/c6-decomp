#pragma once
#include "GameCore/Game/Gossip/RegistrationEntry.hpp"
namespace GameCore::Game::Gossip {
inline RegistrationEntry::RegistrationEntry() = default;
}
namespace GameCore::Game::Gossip {
inline RegistrationEntry::RegistrationEntry(CreateFunc* pCreate, SubscribeToSignalsFunc* pSubscribe,
                                     UnsubscribeFromSignalsFunc* pUnsubscribe)
    : m_pCreate(pCreate), m_pSubscribe(pSubscribe), m_pUnsubscribe(pUnsubscribe) {}
}
