#include "GameCore/Game/History/DisloyalCityKeptMomentDispatcher.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Functions.inl"

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e5820
bool DisloyalCityKeptMomentDispatcher::Initialize() {
    if (auto* game = Context::Globals::EditGame()) {
        Listen(game->GetSignals().OnDisloyalCityKept,
               Message::Slot(this, &DisloyalCityKeptMomentDispatcher::OnSignal));
    }
    return true;
}

} // namespace GameCore::Game::History
