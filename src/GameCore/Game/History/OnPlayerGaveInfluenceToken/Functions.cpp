#include "GameCore/Game/History/OnPlayerGaveInfluenceToken/Functions.hpp"
#include "GameCore/Game/History/Unsubscribe.hpp"

namespace GameCore::Game::History::OnPlayerGaveInfluenceToken {

// Linux XP2 RVA 0x29e26f0
void UnsubscribeFromSignal(GameCore::Message::Handle handle) {
    Simulation::History::Unsubscribe(handle);
}

} // namespace GameCore::Game::History::OnPlayerGaveInfluenceToken
