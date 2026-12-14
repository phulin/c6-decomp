#include "GameCore/Game/History/OnPlayerLevyMilitary/Functions.hpp"
#include "GameCore/Game/History/Unsubscribe.hpp"

namespace GameCore::Game::History::OnPlayerLevyMilitary {

// Linux XP2 RVA 0x29e2930
void UnsubscribeFromSignal(GameCore::Message::Handle handle) {
    Simulation::History::Unsubscribe(handle);
}

} // namespace GameCore::Game::History::OnPlayerLevyMilitary
