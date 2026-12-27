#include "GameCore/Game/History/GameEraChangedMomentDispatcher.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/History/Moment.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Functions.inl"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Types/Functions.hpp"
#include "au/GameCore/Game/History/GameEraChangedMomentDispatcher.cpp.h"

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e5dd0
bool GameEraChangedMomentDispatcher::Initialize() {
    if (auto* game = Context::Globals::EditGame()) {
        Listen(game->GetSignals().OnGameEraChanged,
               Message::Slot(this, &GameEraChangedMomentDispatcher::OnSignal));
    }
    return true;
}

// Linux XP2 RVA 0x29e5e40
void GameEraChangedMomentDispatcher::OnSignal(GameCore::EraTypes,
                                               GameCore::EraTypes eNewEra) {
    if (!GameCore::Context::Globals::GetGame()) return;

    const auto* configuration = GameCore::Context::Globals::GetConfiguration();
    if (!configuration) return;
    if (GameCore::Types::GetIndex(configuration->GetStartEra()) == eNewEra) return;

    for (GameCore::PlayerTypes ePlayer :
         GameCore::Context::Globals::GetPlayerManager().GetAliveMajorIDs()) {
        GameCore::MomentTypes eMoment;
        if (GameCore::Game::Eras::Get().HasHeroicGoldenAge(ePlayer)) {
            eMoment = GameCore::MomentTypes::MOMENT_GAME_ERA_STARTED_WITH_HEROIC_AGE;
        } else if (GameCore::Game::Eras::Get().HasGoldenAge(ePlayer)) {
            eMoment = GameCore::MomentTypes::MOMENT_GAME_ERA_STARTED_WITH_GOLDEN_AGE;
        } else if (GameCore::Game::Eras::Get().HasDarkAge(ePlayer)) {
            eMoment = GameCore::MomentTypes::MOMENT_GAME_ERA_STARTED_WITH_DARK_AGE;
        } else {
            eMoment = GameCore::MomentTypes::MOMENT_GAME_ERA_STARTED_WITH_NORMAL_AGE;
        }

        GameCore::Game::History::Moment moment(eMoment, ePlayer, GameCore::PlotCoord());
        moment.SetExtraData(GameCore::MomentDataTypes::MOMENT_DATA_PLAYER_ERA,
                            static_cast<int>(eNewEra));
        HandleMoment(moment);
    }
}

} // namespace GameCore::Game::History

#include "GameCore/AutoRegister.inl"
namespace {
GameCore::AutoRegister<GameCore::Game::History::IHistoricMomentDispatcher, GameCore::Game::History::GameEraChangedMomentDispatcher> autoregGameEraChangedMomentDispatcher;
}
