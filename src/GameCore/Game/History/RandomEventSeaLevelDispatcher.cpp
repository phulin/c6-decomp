#include "GameCore/Game/History/RandomEventSeaLevelDispatcher.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/History/Moment.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Functions.inl"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/PlotCoord.hpp"
#include "au/GameCore/Game/History/RandomEventSeaLevelDispatcher.cpp.h"

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e6b80
bool RandomEventSeaLevelDispatcher::Initialize() {
    if (auto* game = Context::Globals::EditGame()) {
        Listen(game->GetSignals().OnRandomEventSeaLevel,
               Message::Slot(this, &RandomEventSeaLevelDispatcher::OnSignal));
    }
    return true;
}

// Linux XP2 RVA 0x29e6bf0
void RandomEventSeaLevelDispatcher::OnSignal(GameCore::RandomEventTypes eRandomEvent) {
    if (eRandomEvent == GameCore::RandomEventTypes::NO_RANDOM_EVENT) return;

    for (GameCore::PlayerTypes ePlayer : Context::Globals::GetPlayerManager().GetAliveMajorIDs()) {
        Moment moment(MomentTypes::MOMENT_CLIMATE_CHANGE_PHASE, ePlayer, PlotCoord());
        moment.SetExtraData(MomentDataTypes::MOMENT_DATA_RANDOM_EVENT,
                            static_cast<int>(eRandomEvent));
        HandleMoment(moment);
    }
}

} // namespace GameCore::Game::History

#include "GameCore/AutoRegister.inl"
namespace {
GameCore::AutoRegister<GameCore::Game::History::IHistoricMomentDispatcher, GameCore::Game::History::RandomEventSeaLevelDispatcher> autoregRandomEventSeaLevelDispatcher;
}
