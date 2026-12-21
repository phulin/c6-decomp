#include "GameCore/Game/History/ReligionFoundedMomentDispatcher.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Functions.inl"

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e6cb0
bool ReligionFoundedMomentDispatcher::Initialize() {
    if (auto* game = Context::Globals::EditGame()) {
        Listen(game->GetSignals().OnReligionFounded,
               Message::Slot(this, &ReligionFoundedMomentDispatcher::OnSignal));
    }
    return true;
}

} // namespace GameCore::Game::History
