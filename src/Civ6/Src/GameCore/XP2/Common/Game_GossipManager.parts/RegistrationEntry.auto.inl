#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.h"
namespace GameCore::Game::Gossip {
}
namespace GameCore::Game::Gossip {
inline RegistrationEntry::RegistrationEntry(CreateFunc* pCreate, SubscribeToSignalsFunc* pSubscribe,
                                     UnsubscribeFromSignalsFunc* pUnsubscribe)
    : m_pCreate(pCreate), m_pSubscribe(pSubscribe), m_pUnsubscribe(pUnsubscribe) {}
}
