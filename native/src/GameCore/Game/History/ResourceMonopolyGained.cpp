#include "GameCore/Game/History/ResourceMonopolyGained.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Functions.inl"

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e3890
bool ResourceMonopolyGained::Initialize() {
    if (auto* game = Context::Globals::EditGame()) {
        Listen(game->GetSignals().OnResourceMonopolyGained,
               Message::Slot(this, &ResourceMonopolyGained::OnSignal));
    }
    return true;
}

} // namespace GameCore::Game::History
