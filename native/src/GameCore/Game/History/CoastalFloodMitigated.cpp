#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Game/History/CoastalFloodMitigated.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Functions.inl"
#include "GameCore/Player/CityID.hpp"

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e5410
bool CoastalFloodMitigated::Initialize() {
    if (auto* game = Context::Globals::EditGame()) {
        Listen(game->GetSignals().OnCoastalFloodMitigated,
               Message::Slot(this, &CoastalFloodMitigated::OnSignal));
    }
    return true;
}

} // namespace GameCore::Game::History
