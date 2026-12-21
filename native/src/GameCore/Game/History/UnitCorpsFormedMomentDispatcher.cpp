#include "GameCore/Game/History/UnitCorpsFormedMomentDispatcher.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Functions.inl"

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e78d0
bool UnitCorpsFormedMomentDispatcher::Initialize() {
    if (auto* game = Context::Globals::EditGame()) {
        Listen(game->GetSignals().OnUnitCorpsFormed,
               Message::Slot(this, &UnitCorpsFormedMomentDispatcher::OnSignal));
    }
    return true;
}

} // namespace GameCore::Game::History
