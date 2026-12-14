#include "GameCore/Game/History/OnWorldCircumnavigated/Functions.hpp"
#include "GameCore/Game/History/Unsubscribe.hpp"

namespace GameCore::Game::History::OnWorldCircumnavigated {

// Linux XP2 RVA 0x29e3460
void UnsubscribeFromSignal(GameCore::Message::Handle handle) {
    Simulation::History::Unsubscribe(handle);
}

} // namespace GameCore::Game::History::OnWorldCircumnavigated
