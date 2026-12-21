#include "GameCore/Game/History/RandomEventSeaLevelDispatcher.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Functions.inl"

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e6b80
bool RandomEventSeaLevelDispatcher::Initialize() {
    if (auto* game = Context::Globals::EditGame()) {
        Listen(game->GetSignals().OnRandomEventSeaLevel,
               Message::Slot(this, &RandomEventSeaLevelDispatcher::OnSignal));
    }
    return true;
}

} // namespace GameCore::Game::History
