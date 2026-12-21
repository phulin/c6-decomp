#include "GameCore/Game/History/CityPopulationChangedMomentDispatcher.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Functions.inl"

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e4b80
bool CityPopulationChangedMomentDispatcher::Initialize() {
    if (auto* game = Context::Globals::EditGame()) {
        Listen(game->GetSignals().OnCityPopulationChanged,
               Message::Slot(this, &CityPopulationChangedMomentDispatcher::OnSignal));
    }
    return true;
}

} // namespace GameCore::Game::History
