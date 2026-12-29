#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/CityPopulationChangedMomentDispatcher.hpp"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "au/GameCore/Game/History/CityPopulationChangedMomentDispatcher.cpp.h"

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e4b80
bool CityPopulationChangedMomentDispatcher::Initialize() {
    if (auto* game = Context::Globals::EditGame()) {
        Listen(game->GetSignals().OnCityPopulationChanged,
               Message::Slot(this, &CityPopulationChangedMomentDispatcher::OnSignal));
    }
    return true;
}

// Linux XP2 RVA 0x29e4bf0
void CityPopulationChangedMomentDispatcher::OnSignal(const City::Instance* city, int iChange) {
    const int population = city->GetPopulation();
    const int previousPopulation = population - iChange;
    const auto owner = city->GetOwner();

    MomentTypes type;
    if (population >= 25 && previousPopulation <= 24) {
        type = MomentTypes::MOMENT_CITY_SIZE_EXTRA_LARGE_FIRST_IN_WORLD;
        if (HasMoment(type, PlayerTypes::NO_PLAYER)) {
            if (HasMoment(type, owner)) return;
            type = MomentTypes::MOMENT_CITY_SIZE_EXTRA_LARGE_FIRST;
            if (HasMoment(MomentTypes::MOMENT_CITY_SIZE_EXTRA_LARGE_FIRST, owner)) return;
        }
    } else if (population >= 20 && previousPopulation <= 19) {
        type = MomentTypes::MOMENT_CITY_SIZE_LARGE_FIRST_IN_WORLD;
        if (HasMoment(type, PlayerTypes::NO_PLAYER)) {
            if (HasMoment(type, owner)) return;
            type = MomentTypes::MOMENT_CITY_SIZE_LARGE_FIRST;
            if (HasMoment(MomentTypes::MOMENT_CITY_SIZE_LARGE_FIRST, owner)) return;
        }
    } else if (population >= 15 && previousPopulation <= 14) {
        type = MomentTypes::MOMENT_CITY_SIZE_MEDIUM_FIRST_IN_WORLD;
        if (HasMoment(type, PlayerTypes::NO_PLAYER)) {
            if (HasMoment(type, owner)) return;
            type = MomentTypes::MOMENT_CITY_SIZE_MEDIUM_FIRST;
            if (HasMoment(MomentTypes::MOMENT_CITY_SIZE_MEDIUM_FIRST, owner)) return;
        }
    } else if (population >= 10 && previousPopulation <= 9) {
        type = MomentTypes::MOMENT_CITY_SIZE_SMALL_FIRST_IN_WORLD;
        if (HasMoment(type, PlayerTypes::NO_PLAYER)) {
            if (HasMoment(type, owner)) return;
            type = MomentTypes::MOMENT_CITY_SIZE_SMALL_FIRST;
            if (HasMoment(MomentTypes::MOMENT_CITY_SIZE_SMALL_FIRST, owner)) return;
        }
    } else {
        return;
    }
    Moment moment(type, owner, PlotCoord());
    if (city) moment.SetCityName(city->GetName());
    HandleMoment(moment);
}

} // namespace GameCore::Game::History

#include "Civ6/Src/GameCore/Core/Common/StaticRegistry.parts/AutoRegister.inl"
namespace {
GameCore::AutoRegister<GameCore::Game::History::IHistoricMomentDispatcher, GameCore::Game::History::CityPopulationChangedMomentDispatcher> autoregCityPopulationChangedMomentDispatcher;
}

#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/CityPowerGeneratedFromResource.hpp"
#include "Reconstruction/inc/GameCore/Definitions/GetResourceDefinitions.hpp"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "au/GameCore/Game/History/CityPowerGeneratedFromResource.cpp.h"

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e4de0
bool CityPowerGeneratedFromResource::Initialize() {
    if (auto* game = Context::Globals::EditGame()) {
        Listen(game->GetSignals().OnCityPowerGeneratedFromResource,
               Message::Slot(this, &CityPowerGeneratedFromResource::OnSignal));
    }
    return true;
}

// Linux XP2 RVA 0x29e4e50
void CityPowerGeneratedFromResource::OnSignal(const GameCore::City::Instance* pkCity,
                                               GameCore::ResourceTypes eResource) {
    if (!pkCity || eResource == GameCore::ResourceTypes::NO_RESOURCE) return;
    if (!GameCore::Definitions::GetResourceDefinitions().Find(static_cast<uint>(eResource))) return;

    GameCore::MomentTypes type = GameCore::MomentTypes::MOMENT_CITY_POWER_GENERATED_FROM_RESOURCE_FIRST_IN_WORLD;
    if (HasMoment(type, GameCore::PlayerTypes::NO_PLAYER)) {
        if (HasMoment(type, pkCity->GetOwner()) ||
            HasMoment(GameCore::MomentTypes::MOMENT_CITY_POWER_GENERATED_FROM_RESOURCE_FIRST,
                      pkCity->GetOwner()))
            return;
        type = GameCore::MomentTypes::MOMENT_CITY_POWER_GENERATED_FROM_RESOURCE_FIRST;
    }

    Moment moment(type, pkCity->GetOwner(), pkCity->GetLocation());
    moment.SetCityName(pkCity->GetName());
    moment.SetExtraData(GameCore::MomentDataTypes::MOMENT_DATA_RESOURCE, static_cast<int>(eResource));
    HandleMoment(moment);
}

} // namespace GameCore::Game::History

#include "Civ6/Src/GameCore/Core/Common/StaticRegistry.parts/AutoRegister.inl"
namespace {
GameCore::AutoRegister<GameCore::Game::History::IHistoricMomentDispatcher, GameCore::Game::History::CityPowerGeneratedFromResource> autoregCityPowerGeneratedFromResource;
}

#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/CityTransferredMomentDispatcher.hpp"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "au/GameCore/Game/History/CityTransferredMomentDispatcher.cpp.h"

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e4fa0
bool CityTransferredMomentDispatcher::Initialize() {
    if (auto* game = Context::Globals::EditGame()) {
        Listen(game->GetSignals().OnCityTransferred,
               Message::Slot(this, &CityTransferredMomentDispatcher::OnSignal));
    }
    return true;
}

// Linux XP2 RVA 0x29e5010
void CityTransferredMomentDispatcher::OnSignal(
        const GameCore::City::Instance* pkCity, GameCore::PlayerTypes eNewOwner,
        GameCore::CityTransferTypes eTransfer) {
    if (!pkCity || eNewOwner == GameCore::PlayerTypes::NO_PLAYER) return;

    const auto owner = pkCity->GetOwner();
    const auto& player = Context::Globals::GetPlayer(owner);
    const auto originalOwner = pkCity->GetOriginalOwner();
    if (eTransfer != GameCore::CityTransferTypes::BY_CULTURAL_IDENTITY &&
        originalOwner == eNewOwner &&
        !HasMomentWithActionPlot(
            GameCore::MomentTypes::MOMENT_CITY_TRANSFERRED_TO_ORIGINAL_OWNER,
            pkCity->GetLocation(), eNewOwner)) {
        Moment moment(GameCore::MomentTypes::MOMENT_CITY_TRANSFERRED_TO_ORIGINAL_OWNER,
                      eNewOwner, pkCity->GetLocation());
        HandleMoment(moment);
    }

    if (player.IsMajor()) {
        auto type = GameCore::MomentTypes::NO_MOMENT;
        if (pkCity->IsOriginalCapital() && pkCity->GetOriginalOwner() == owner &&
            pkCity->GetOriginalOwner() != eNewOwner) {
            type = GameCore::MomentTypes::MOMENT_CITY_TRANSFERRED_FOREIGN_CAPITAL;
        }
        if (player.GetCities().GetCount() <= 1) {
            type = GameCore::MomentTypes::MOMENT_CITY_TRANSFERRED_PLAYER_DEFEATED;
        }
        if (type == GameCore::MomentTypes::NO_MOMENT) return;

        Moment moment(type, eNewOwner, pkCity->GetLocation());
        moment.SetExtraData(GameCore::MomentDataTypes::MOMENT_DATA_TARGET_PLAYER,
                            static_cast<int>(owner));
        HandleMoment(moment);
    }
}

} // namespace GameCore::Game::History

#include "Civ6/Src/GameCore/Core/Common/StaticRegistry.parts/AutoRegister.inl"
namespace {
GameCore::AutoRegister<GameCore::Game::History::IHistoricMomentDispatcher, GameCore::Game::History::CityTransferredMomentDispatcher> autoregCityTransferredMomentDispatcher;
}

#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/CivicCompletedMomentDispatcher.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Era.h"
#include "Reconstruction/inc/GameCore/Rules/Era/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Era_Shared.h"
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

#include "Civ6/Src/GameCore/Core/Common/StaticRegistry.parts/AutoRegister.inl"
namespace {
GameCore::AutoRegister<GameCore::Game::History::IHistoricMomentDispatcher, GameCore::Game::History::CivicCompletedMomentDispatcher> autoregCivicCompletedMomentDispatcher;
}

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/CoastalFloodMitigated.hpp"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "au/GameCore/Game/History/CoastalFloodMitigated.cpp.h"

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e5410
bool CoastalFloodMitigated::Initialize() {
    if (auto* game = Context::Globals::EditGame()) {
        Listen(game->GetSignals().OnCoastalFloodMitigated,
               Message::Slot(this, &CoastalFloodMitigated::OnSignal));
    }
    return true;
}

// Linux XP2 RVA 0x29e5480
void CoastalFloodMitigated::OnSignal(GameCore::Player::CityID kMitigatingCity,
                                     GameCore::CoastalLowlandTypes eCoastalLowland) {
    if (!kMitigatingCity.IsValid() ||
        eCoastalLowland == GameCore::CoastalLowlandTypes::NO_COASTAL_LOWLAND) {
        return;
    }

    const auto* city = GameCore::City::CManager::GetCity(kMitigatingCity);
    if (!city) return;

    const auto owner = city->GetOwner();
    const auto type = GameCore::MomentTypes::MOMENT_MITIGATED_COASTAL_FLOOD;
    if (HasMoment(type, owner)) return;

    Moment moment(type, city->GetOwner(), city->GetLocation());
    moment.SetCityName(city->GetName());
    HandleMoment(moment);
}

} // namespace GameCore::Game::History

#include "Civ6/Src/GameCore/Core/Common/StaticRegistry.parts/AutoRegister.inl"
namespace {
GameCore::AutoRegister<GameCore::Game::History::IHistoricMomentDispatcher, GameCore::Game::History::CoastalFloodMitigated> autoregCoastalFloodMitigated;
}
