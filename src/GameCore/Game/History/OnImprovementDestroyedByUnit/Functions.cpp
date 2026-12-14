#include "GameCore/Game/History/OnImprovementDestroyedByUnit/Functions.hpp"
#include "GameCore/Game/History/Unsubscribe.hpp"

namespace GameCore::Game::History::OnImprovementDestroyedByUnit {

// Linux XP2 RVA 0x29e2200
void UnsubscribeFromSignal(GameCore::Message::Handle handle) {
    Simulation::History::Unsubscribe(handle);
}

} // namespace GameCore::Game::History::OnImprovementDestroyedByUnit
