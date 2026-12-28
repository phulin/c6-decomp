#include "GameCore/Game/History/HeroCreated.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/HeroClass.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/History/Moment.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Functions.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "au/GameCore/Game/History/HeroCreated.cpp.h"

namespace GameCore::Game::History {





} // namespace GameCore::Game::History

#include "GameCore/AutoRegister.inl"
namespace {
GameCore::AutoRegister<GameCore::Game::History::IHistoricMomentDispatcher, GameCore::Game::History::HeroCreated> autoregHeroCreated;
}

namespace GameCore::Game::History {

bool HeroCreated::Initialize() {
    if (auto* game = Context::Globals::EditGame()) {
        Listen(game->GetSignals().OnHeroCreated,
               Message::Slot(this, &HeroCreated::OnSignal));
    }
    return true;
}

} // namespace GameCore::Game::History
