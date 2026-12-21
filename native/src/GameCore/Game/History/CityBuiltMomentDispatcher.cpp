#include "GameCore/Game/History/CityBuiltMomentDispatcher.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Functions.inl"

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e3ef0
bool CityBuiltMomentDispatcher::Initialize() {
    if (auto* game = Context::Globals::EditGame()) {
        Listen(game->GetSignals().OnCityBuilt,
               Message::Slot(this, &CityBuiltMomentDispatcher::OnSignal));
    }
    return true;
}

} // namespace GameCore::Game::History
