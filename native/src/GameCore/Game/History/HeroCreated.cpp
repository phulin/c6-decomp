#include "GameCore/Game/History/HeroCreated.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Functions.inl"

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e34a0
bool HeroCreated::Initialize() {
    if (auto* game = Context::Globals::EditGame()) {
        Listen(game->GetSignals().OnHeroCreated,
               Message::Slot(this, &HeroCreated::OnSignal));
    }
    return true;
}

} // namespace GameCore::Game::History
