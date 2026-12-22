#include "GameCore/Game/Gossip/RegistrationEntry.hpp"

namespace GameCore::Game::Gossip {

// Linux XP2 RVA 0x29b5980
RegistrationEntry::RegistrationEntry() = default;

// Linux XP2 RVA 0x29b3720
RegistrationEntry::RegistrationEntry(CreateFunc* pCreate, SubscribeToSignalsFunc* pSubscribe,
                                     UnsubscribeFromSignalsFunc* pUnsubscribe)
    : m_pCreate(pCreate), m_pSubscribe(pSubscribe), m_pUnsubscribe(pUnsubscribe) {}

} // namespace GameCore::Game::Gossip
