#include "GameCore/Game/History/CivicCompletedMomentDispatcher.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/History/Moment.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Functions.inl"
#include "GameCore/MomentDataTypes.hpp"
#include "GameCore/MomentTypes.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Rules/Era/Instance.hpp"
#include "GameCore/Rules/Era/Functions.hpp"
#include "GameCore/Rules/Era/Shared/Instance.hpp"
#include "au/GameCore/Game/History/CivicCompletedMomentDispatcher.cpp.h"

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e51c0
bool CivicCompletedMomentDispatcher::Initialize() {
    if (auto* game = Context::Globals::EditGame()) {
        Listen(game->GetSignals().OnCivicCulturevated,
               Message::Slot(this, &CivicCompletedMomentDispatcher::OnSignal));
    }
    return true;
}

// Linux XP2 RVA 0x29e5230
void CivicCompletedMomentDispatcher::OnSignal(Player::Instance* player, CivicTypes civicType) {
    if (!player || civicType == static_cast<CivicTypes>(-1)) return;

    const PlayerTypes playerID = player->GetID();
    const auto* civic = Definitions::GetCivicDefinitions().At(static_cast<uint32_t>(civicType));
    if (!civic) return;

    const auto* era = civic->GetEraReference();
    if (!era) return;
    const EraTypes eEra = static_cast<EraTypes>(era->GetEraTypeHash());

    const auto* configuration = Context::Globals::GetConfiguration();
    if (!configuration) return;
    const EraTypes startEra = configuration->GetStartEra();
    if (startEra == eEra) return;
    if (Rules::Era::Get().GetMaxEra(startEra, eEra) == startEra) return;

    bool firstInWorld = true;
    bool completedOnce = false;
    Player::Manager& playerManager = Player::Manager::GetInstance();
    const auto& players = playerManager.GetWasEverAlive();
    for (Player::Instance *const& current : players) {
        int completed = current->GetStats().GetNumCivicsCulturevatedPerEra(eEra);
        if (current->GetID() == playerID) {
            completedOnce = completed == 1;
        } else if (completed > 0) {
            firstInWorld = false;
        }
    }

    firstInWorld = completedOnce && firstInWorld;

    MomentTypes momentType = MomentTypes::NO_MOMENT;
    if (firstInWorld) {
        momentType = MomentTypes::MOMENT_CIVIC_CULTURVATED_IN_ERA_FIRST_IN_WORLD;
    } else if (completedOnce == true) {
        momentType = MomentTypes::MOMENT_CIVIC_CULTURVATED_IN_ERA_FIRST;
    }

    if (momentType != MomentTypes::NO_MOMENT) {
        Moment moment(momentType, playerID, PlotCoord());
        moment.SetExtraData(MomentDataTypes::MOMENT_DATA_PLAYER_ERA, static_cast<int>(eEra));
        moment.SetExtraData(MomentDataTypes::MOMENT_DATA_CIVIC, static_cast<int>(civicType));
        HandleMoment(moment);
    }
}

} // namespace GameCore::Game::History

#include "GameCore/AutoRegister.inl"
namespace {
GameCore::AutoRegister<GameCore::Game::History::IHistoricMomentDispatcher, GameCore::Game::History::CivicCompletedMomentDispatcher> autoregCivicCompletedMomentDispatcher;
}
