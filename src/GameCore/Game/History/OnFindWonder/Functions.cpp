#include "GameCore/Game/History/OnFindWonder/Functions.hpp"
#include "GameCore/Game/History/Unsubscribe.hpp"

namespace GameCore::Game::History::OnFindWonder {

// Linux XP2 RVA 0x29e1f10
void UnsubscribeFromSignal(GameCore::Message::Handle handle) {
    Simulation::History::Unsubscribe(handle);
}

} // namespace GameCore::Game::History::OnFindWonder
