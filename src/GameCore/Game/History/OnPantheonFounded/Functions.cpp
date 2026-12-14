#include "GameCore/Game/History/OnPantheonFounded/Functions.hpp"
#include "GameCore/Game/History/Unsubscribe.hpp"

namespace GameCore::Game::History::OnPantheonFounded {

// Linux XP2 RVA 0x29e23f0
void UnsubscribeFromSignal(GameCore::Message::Handle handle) {
    Simulation::History::Unsubscribe(handle);
}

} // namespace GameCore::Game::History::OnPantheonFounded
