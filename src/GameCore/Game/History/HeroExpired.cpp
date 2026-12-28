#include "GameCore/Game/History/HeroExpired.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/History/Moment.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Functions.inl"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "au/GameCore/Game/History/HeroExpired.cpp.h"

namespace GameCore::Game::History {





} // namespace GameCore::Game::History

#include "GameCore/AutoRegister.inl"
namespace {
GameCore::AutoRegister<GameCore::Game::History::IHistoricMomentDispatcher, GameCore::Game::History::HeroExpired> autoregHeroExpired;
}

namespace GameCore::Game::History {

bool HeroExpired::Initialize() {
    if (auto* game = Context::Globals::EditGame()) {
        Listen(game->GetSignals().OnHeroExpired,
               Message::Slot(this, &HeroExpired::OnSignal));
    }
    return true;
}

} // namespace GameCore::Game::History
