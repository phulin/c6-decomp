#include "GameCore/Game/History/UnitTourismBombMomentDispatcher.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Functions.inl"
#include "GameCore/PlotCoord.hpp"

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e7f90
bool UnitTourismBombMomentDispatcher::Initialize() {
    if (auto* game = Context::Globals::EditGame()) {
        Listen(game->GetSignals().OnUnitTourismBomb,
               Message::Slot(this, &UnitTourismBombMomentDispatcher::OnSignal));
    }
    return true;
}

} // namespace GameCore::Game::History
