#include "GameCore/Game/History/CivicCompletedMomentDispatcher.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Functions.inl"

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e51c0
bool CivicCompletedMomentDispatcher::Initialize() {
    if (auto* game = Context::Globals::EditGame()) {
        Listen(game->GetSignals().OnCivicCulturevated,
               Message::Slot(this, &CivicCompletedMomentDispatcher::OnSignal));
    }
    return true;
}

} // namespace GameCore::Game::History
