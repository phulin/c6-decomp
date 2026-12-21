#include "GameCore/Game/History/CityPowerGeneratedFromResource.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Functions.inl"

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e4de0
bool CityPowerGeneratedFromResource::Initialize() {
    if (auto* game = Context::Globals::EditGame()) {
        Listen(game->GetSignals().OnCityPowerGeneratedFromResource,
               Message::Slot(this, &CityPowerGeneratedFromResource::OnSignal));
    }
    return true;
}

} // namespace GameCore::Game::History
