#include "GameCore/Game/History/OnPlotTriggerGoodyHut/Functions.hpp"
#include "GameCore/Game/History/Unsubscribe.hpp"

namespace GameCore::Game::History::OnPlotTriggerGoodyHut {

// Linux XP2 RVA 0x29e30a0
void UnsubscribeFromSignal(GameCore::Message::Handle handle) {
    Simulation::History::Unsubscribe(handle);
}

} // namespace GameCore::Game::History::OnPlotTriggerGoodyHut
