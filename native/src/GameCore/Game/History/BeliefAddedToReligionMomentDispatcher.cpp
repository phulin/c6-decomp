#include "GameCore/Game/History/BeliefAddedToReligionMomentDispatcher.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Functions.inl"

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e3b60
bool BeliefAddedToReligionMomentDispatcher::Initialize() {
    if (auto* game = Context::Globals::EditGame()) {
        Listen(game->GetSignals().OnBeliefAddedToReligion,
               Message::Slot(this, &BeliefAddedToReligionMomentDispatcher::OnSignal));
    }
    return true;
}

} // namespace GameCore::Game::History
