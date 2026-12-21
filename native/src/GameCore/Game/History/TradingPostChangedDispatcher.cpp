#include "GameCore/Game/History/TradingPostChangedDispatcher.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Functions.inl"

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e7240
bool TradingPostChangedDispatcher::Initialize() {
    if (auto* game = Context::Globals::EditGame()) {
        Listen(game->GetSignals().OnTradingPostChanged,
               Message::Slot(this, &TradingPostChangedDispatcher::OnSignal));
    }
    return true;
}

} // namespace GameCore::Game::History
