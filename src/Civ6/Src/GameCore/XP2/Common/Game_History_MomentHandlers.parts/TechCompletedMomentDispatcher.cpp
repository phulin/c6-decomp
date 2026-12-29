#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/TechCompletedMomentDispatcher.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Rules/Era/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Era.h"
#include "au/GameCore/Game/History/TechCompletedMomentDispatcher.cpp.h"

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e6ff0
bool TechCompletedMomentDispatcher::Initialize() {
    if (auto* game = Context::Globals::EditGame()) {
        Listen(game->GetSignals().OnTechnologyResearched,
               Message::Slot(this, &TechCompletedMomentDispatcher::OnSignal));
    }
    return true;
}

// Linux XP2 RVA 0x29e7060
void TechCompletedMomentDispatcher::OnSignal(Player::Instance* player, TechTypes technology) {
    if (!player || technology == static_cast<TechTypes>(-1)) return;

    const PlayerTypes playerId = player->GetID();
    const auto* definition = Definitions::GetTechnologyDefinitions().At(static_cast<uint>(technology));
    if (!definition) return;

    const auto* era = definition->GetEraReference();
    if (!era) return;
    const EraTypes eEra = static_cast<EraTypes>(era->GetEraTypeHash());

    const auto* configuration = Context::Globals::GetConfiguration();
    if (!configuration) return;
    const EraTypes startEra = configuration->GetStartEra();
    if (startEra == eEra) return;
    if (Rules::Era::Get().GetMaxEra(startEra, eEra) == startEra) return;

    bool firstInWorld = true;
    bool firstTechnologyForPlayer = false;
    Player::Manager& playerManager = Player::Manager::GetInstance();
    const auto& players = playerManager.GetWasEverAlive();
    for (const auto& otherPlayer : players) {
        int count = otherPlayer->GetStats().GetNumTechnologiesResearchedPerEra(eEra);
        if (otherPlayer->GetID() == playerId) {
            firstTechnologyForPlayer = count == 1;
        } else if (count > 0) {
            firstInWorld = false;
        }
    }

    firstInWorld = firstTechnologyForPlayer && firstInWorld;

    MomentTypes momentType = MomentTypes::NO_MOMENT;
    if (firstInWorld) {
        momentType = MomentTypes::MOMENT_TECH_RESEARCHED_IN_ERA_FIRST_IN_WORLD;
    } else if (firstTechnologyForPlayer == true) {
        momentType = MomentTypes::MOMENT_TECH_RESEARCHED_IN_ERA_FIRST;
    }

    if (momentType != MomentTypes::NO_MOMENT) {
        Moment moment(momentType, playerId, PlotCoord());
        moment.SetExtraData(MomentDataTypes::MOMENT_DATA_PLAYER_ERA, static_cast<int>(eEra));
        moment.SetExtraData(MomentDataTypes::MOMENT_DATA_TECHNOLOGY, static_cast<int>(technology));
        HandleMoment(moment);
    }
}

} // namespace GameCore::Game::History

#include "Civ6/Src/GameCore/Core/Common/StaticRegistry.parts/AutoRegister.inl"
namespace {
GameCore::AutoRegister<GameCore::Game::History::IHistoricMomentDispatcher, GameCore::Game::History::TechCompletedMomentDispatcher> autoregTechCompletedMomentDispatcher;
}

#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/TradingPostChangedDispatcher.hpp"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "au/GameCore/Game/History/TradingPostChangedDispatcher.cpp.h"

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e7240
bool TradingPostChangedDispatcher::Initialize() {
    if (auto* game = Context::Globals::EditGame()) {
        Listen(game->GetSignals().OnTradingPostChanged,
               Message::Slot(this, &TradingPostChangedDispatcher::OnSignal));
    }
    return true;
}

// Linux XP2 RVA 0x29e72b0
void TradingPostChangedDispatcher::OnSignal(const GameCore::City::Instance& city,
                                            GameCore::PlayerTypes player,
                                            bool constructed) {
    if (!constructed || player == city.GetOwner() || city.IsCityState()) return;

    {
        auto other = Context::Globals::GetPlayer(city.GetOwner()).GetCities().begin();
        const auto end = Context::Globals::GetPlayer(city.GetOwner()).GetCities().end();
        for (; other != end; ++other) {
            const auto& otherCity = *other;
            if (otherCity.GetComponentID() != city.GetComponentID() &&
                (otherCity.GetTrade().HasActiveTradingPost(player) ||
                 otherCity.GetTrade().HasInactiveTradingPost(player))) {
                return;
            }
        }
    }

    bool complete = false;
    for (const auto* candidate : Context::Globals::GetPlayerManager().GetAliveMajors()) {
        if (!candidate) continue;

        bool all = true;
        for (const auto opponent : Context::Globals::GetPlayerManager().GetAliveMajorIDs()) {
            if (candidate->GetID() != opponent &&
                !candidate->GetTrade().HasTradingPostInOpponentCity(opponent, false)) {
                all = false;
                break;
            }
        }
        if (all && candidate->GetID() == player) complete = true;
    }

    if (complete) {
        const auto type = static_cast<GameCore::MomentTypes>(0x1859a943);
        if (!HasMoment(type, static_cast<GameCore::PlayerTypes>(-1))) {
            Moment moment(type, player, city.GetLocation());
            HandleMoment(moment);
        } else {
            if (HasMoment(type, player) ||
                HasMoment(static_cast<GameCore::MomentTypes>(0x53fd2135), player)) {
                return;
            }

            Moment moment(static_cast<GameCore::MomentTypes>(0x53fd2135), player,
                          city.GetLocation());
            HandleMoment(moment);
        }
    } else {
        if (HasMomentWithData(static_cast<GameCore::MomentTypes>(0x8c22ce24),
                              static_cast<GameCore::MomentDataTypes>(0xa6fe45c4),
                              static_cast<int>(city.GetOwner()), player)) {
            return;
        }

        Moment moment(static_cast<GameCore::MomentTypes>(0x8c22ce24), player,
                      city.GetLocation());
        moment.SetExtraData(static_cast<GameCore::MomentDataTypes>(0xa6fe45c4),
                            static_cast<int>(city.GetOwner()));
        HandleMoment(moment);
    }
}

} // namespace GameCore::Game::History

#include "Civ6/Src/GameCore/Core/Common/StaticRegistry.parts/AutoRegister.inl"
namespace {
GameCore::AutoRegister<GameCore::Game::History::IHistoricMomentDispatcher, GameCore::Game::History::TradingPostChangedDispatcher> autoregTradingPostChangedDispatcher;
}
