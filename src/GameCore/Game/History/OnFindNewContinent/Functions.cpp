#include "GameCore/Game/History/OnFindNewContinent/Functions.hpp"
#include "GameCore/Game/History/Unsubscribe.hpp"

namespace GameCore::Game::History::OnFindNewContinent {

// Linux XP2 RVA 0x29e1d10
void UnsubscribeFromSignal(GameCore::Message::Handle handle) {
    Simulation::History::Unsubscribe(handle);
}

} // namespace GameCore::Game::History::OnFindNewContinent
