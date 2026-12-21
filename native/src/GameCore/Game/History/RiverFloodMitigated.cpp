#include "GameCore/Game/History/RiverFloodMitigated.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Functions.inl"

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e6e00
bool RiverFloodMitigated::Initialize() {
    if (auto* game = Context::Globals::EditGame()) {
        Listen(game->GetSignals().OnRiverFloodMitigated,
               Message::Slot(this, &RiverFloodMitigated::OnSignal));
    }
    return true;
}

} // namespace GameCore::Game::History
