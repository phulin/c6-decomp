#include "GameCore/Game/History/TechCompletedMomentDispatcher.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Functions.inl"

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e6ff0
bool TechCompletedMomentDispatcher::Initialize() {
    if (auto* game = Context::Globals::EditGame()) {
        Listen(game->GetSignals().OnTechnologyResearched,
               Message::Slot(this, &TechCompletedMomentDispatcher::OnSignal));
    }
    return true;
}

} // namespace GameCore::Game::History
