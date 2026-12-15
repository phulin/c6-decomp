#include "GameCore/Game/Gossip/RegistrationEntry.hpp"

namespace GameCore::Game::Gossip {

// Linux XP2 RVA 0x29b3720
RegistrationEntry::RegistrationEntry(CreateFunc* create, SubscribeToSignalsFunc* subscribe,
                                     UnsubscribeFromSignalsFunc* unsubscribe)
    : m_pCreate(create), m_pSubscribe(subscribe), m_pUnsubscribe(unsubscribe) {}

// Linux XP2 RVA 0x29b5980
RegistrationEntry::RegistrationEntry() = default;

} // namespace GameCore::Game::Gossip
