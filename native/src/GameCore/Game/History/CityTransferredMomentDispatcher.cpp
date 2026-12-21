#include "GameCore/Game/History/CityTransferredMomentDispatcher.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Functions.inl"

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e4fa0
bool CityTransferredMomentDispatcher::Initialize() {
    if (auto* game = Context::Globals::EditGame()) {
        Listen(game->GetSignals().OnCityTransferred,
               Message::Slot(this, &CityTransferredMomentDispatcher::OnSignal));
    }
    return true;
}

} // namespace GameCore::Game::History
