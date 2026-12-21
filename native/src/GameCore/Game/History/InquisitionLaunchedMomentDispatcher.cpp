#include "GameCore/Game/History/InquisitionLaunchedMomentDispatcher.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Functions.inl"

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e6770
bool InquisitionLaunchedMomentDispatcher::Initialize() {
    if (auto* game = Context::Globals::EditGame()) {
        Listen(game->GetSignals().OnInquisitionLaunched,
               Message::Slot(this, &InquisitionLaunchedMomentDispatcher::OnSignal));
    }
    return true;
}

} // namespace GameCore::Game::History
