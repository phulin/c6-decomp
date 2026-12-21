#include "GameCore/Game/History/EmergencyEndedMomentDispatcher.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Functions.inl"

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e5ba0
bool EmergencyEndedMomentDispatcher::Initialize() {
    if (auto* game = Context::Globals::EditGame()) {
        Listen(game->GetSignals().OnEmergencyEnded,
               Message::Slot(this, &EmergencyEndedMomentDispatcher::OnSignal));
    }
    return true;
}

} // namespace GameCore::Game::History
