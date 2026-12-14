#include "GameCore/Game/History/OnPlayersMet/Functions.hpp"
#include "GameCore/Game/History/Unsubscribe.hpp"

namespace GameCore::Game::History::OnPlayersMet {

// Linux XP2 RVA 0x29e2d20
void UnsubscribeFromSignal(GameCore::Message::Handle handle) {
    Simulation::History::Unsubscribe(handle);
}

} // namespace GameCore::Game::History::OnPlayersMet
