#include "GameCore/Game/History/GovernorPromotedMomentDispatcher.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Functions.inl"

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e6100
bool GovernorPromotedMomentDispatcher::Initialize() {
    if (auto* game = Context::Globals::EditGame()) {
        Listen(game->GetSignals().OnGovernorPromoted,
               Message::Slot(this, &GovernorPromotedMomentDispatcher::OnSignal));
    }
    return true;
}

} // namespace GameCore::Game::History
