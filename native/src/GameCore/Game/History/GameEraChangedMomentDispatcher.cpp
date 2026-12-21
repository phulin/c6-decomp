#include "GameCore/Game/History/GameEraChangedMomentDispatcher.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Functions.inl"

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e5dd0
bool GameEraChangedMomentDispatcher::Initialize() {
    if (auto* game = Context::Globals::EditGame()) {
        Listen(game->GetSignals().OnGameEraChanged,
               Message::Slot(this, &GameEraChangedMomentDispatcher::OnSignal));
    }
    return true;
}

} // namespace GameCore::Game::History
