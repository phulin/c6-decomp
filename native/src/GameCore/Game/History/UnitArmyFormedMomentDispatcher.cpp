#include "GameCore/Game/History/UnitArmyFormedMomentDispatcher.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Functions.inl"

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e7740
bool UnitArmyFormedMomentDispatcher::Initialize() {
    if (auto* game = Context::Globals::EditGame()) {
        Listen(game->GetSignals().OnUnitArmyFormed,
               Message::Slot(this, &UnitArmyFormedMomentDispatcher::OnSignal));
    }
    return true;
}

} // namespace GameCore::Game::History
