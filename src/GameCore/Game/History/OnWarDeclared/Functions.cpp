#include "GameCore/Game/History/OnWarDeclared/Functions.hpp"
#include "GameCore/Game/History/Unsubscribe.hpp"

namespace GameCore::Game::History::OnWarDeclared {

// Linux XP2 RVA 0x29e32b0
void UnsubscribeFromSignal(GameCore::Message::Handle handle) {
    Simulation::History::Unsubscribe(handle);
}

} // namespace GameCore::Game::History::OnWarDeclared
