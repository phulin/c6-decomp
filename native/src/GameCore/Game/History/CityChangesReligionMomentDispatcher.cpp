#include "GameCore/Game/History/CityChangesReligionMomentDispatcher.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Functions.inl"

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e48a0
bool CityChangesReligionMomentDispatcher::Initialize() {
    if (auto* game = Context::Globals::EditGame()) {
        Listen(game->GetSignals().OnCityChangesReligion,
               Message::Slot(this, &CityChangesReligionMomentDispatcher::OnSignal));
    }
    return true;
}

} // namespace GameCore::Game::History
