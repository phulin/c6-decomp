#include "GameCore/Game/History/WorldCongressResolutionBidSuccessful.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Functions.inl"

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e81a0
bool WorldCongressResolutionBidSuccessful::Initialize() {
    if (auto* game = Context::Globals::EditGame()) {
        Listen(game->GetSignals().OnWorldCongressResolutionBidSuccessful,
               Message::Slot(this, &WorldCongressResolutionBidSuccessful::OnSignal));
    }
    return true;
}

} // namespace GameCore::Game::History
