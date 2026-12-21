#include "GameCore/Game/History/WorldCongressResolutionVoteSuccessful.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Functions.inl"

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e82b0
bool WorldCongressResolutionVoteSuccessful::Initialize() {
    if (auto* game = Context::Globals::EditGame()) {
        Listen(game->GetSignals().OnWorldCongressResolutionVoteSuccessful,
               Message::Slot(this, &WorldCongressResolutionVoteSuccessful::OnSignal));
    }
    return true;
}

} // namespace GameCore::Game::History
