#include "GameCore/Game/History/GovernorAppointedMomentDispatcher.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Functions.inl"

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e6340
bool GovernorAppointedMomentDispatcher::Initialize() {
    if (auto* game = Context::Globals::EditGame()) {
        Listen(game->GetSignals().OnGovernorAppointed,
               Message::Slot(this, &GovernorAppointedMomentDispatcher::OnSignal));
    }
    return true;
}

} // namespace GameCore::Game::History
