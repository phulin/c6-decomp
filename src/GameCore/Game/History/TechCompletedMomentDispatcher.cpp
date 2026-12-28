#include "GameCore/Game/History/TechCompletedMomentDispatcher.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/History/Moment.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Functions.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Rules/Era/Functions.hpp"
#include "GameCore/Rules/Era/Instance.hpp"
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

#include "GameCore/AutoRegister.inl"
namespace {
GameCore::AutoRegister<GameCore::Game::History::IHistoricMomentDispatcher, GameCore::Game::History::TechCompletedMomentDispatcher> autoregTechCompletedMomentDispatcher;
}
