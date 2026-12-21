#include "GameCore/Game/History/NationalParkCreatedDispatcher.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Functions.inl"
#include "GameCore/PlotCoord.hpp"

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e6890
bool NationalParkCreatedDispatcher::Initialize() {
    if (auto* game = Context::Globals::EditGame()) {
        Listen(game->GetSignals().OnNationalParkConstructed,
               Message::Slot(this, &NationalParkCreatedDispatcher::OnSignal));
    }
    return true;
}

} // namespace GameCore::Game::History
