#include "GameCore/Game/History/OnUnitTriggerGoodyHut/Functions.hpp"
#include "GameCore/Game/History/Unsubscribe.hpp"

namespace GameCore::Game::History::OnUnitTriggerGoodyHut {

// Linux XP2 RVA 0x29e2ee0
void UnsubscribeFromSignal(GameCore::Message::Handle handle) {
    Simulation::History::Unsubscribe(handle);
}

} // namespace GameCore::Game::History::OnUnitTriggerGoodyHut
