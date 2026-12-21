#include "GameCore/Game/History/HeroExpired.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Functions.inl"

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e3730
bool HeroExpired::Initialize() {
    if (auto* game = Context::Globals::EditGame()) {
        Listen(game->GetSignals().OnHeroExpired,
               Message::Slot(this, &HeroExpired::OnSignal));
    }
    return true;
}

} // namespace GameCore::Game::History
