#include "GameCore/Game/Instance.inl"
#include "GameCore/Game/InstancePlayers.inl"
#include "GameCore/Player/Manager.inl"
#include "GameCore/Context/Globals.hpp"
#include "auto/GameCore/Game/Religion.inl"
#include "auto/GameCore/Game/ReligionData.inl"
#include "GameCore/Player/Instance.inl"
#include "auto/GameCore/GameSummary/Instance.inl"
#include "auto/GameCore/GameSummary/Repository.inl"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/Religion.hpp"
#include "auto/GameCore/Player/Cities.inl"
#include "auto/GameCore/Player/Stats.inl"
#include "GameCore/Player/ReligionAccess.inl"
#include "auto/GameCore/Player/Treasury.inl"
#include "auto/GameCore/Definition/Government.inl"
#include "GameCore/Player/TreasuryAccess.inl"
#include "GameCore/GovernmentTypes.hpp"
#include "GameCore/Definitions/GetGovernmentDefinitions.hpp"
#include "auto/GameCore/City/Instance.inl"
#include "auto/GameAttribute.inl"
#include "auto/GameCore/City/Districts.inl"
#include "GameCore/City/Population.inl"
#include "GameCore/City/InstanceYieldAccess.inl"
#include "GameCore/YieldTypes.hpp"
#include "auto/GameCore/Definition/District.inl"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Definitions/GetDistrictDefinitions.hpp"
#include "GameCore/ReligionTypes.hpp"
#include "auto/GameCore/Definition/Unit.inl"
#include "GameCore/Unit/IInstanceType.inl"
#include "GameCore/Definitions/GetUnitDefinitions.hpp"
#include "GameCore/Definition/Building.inl"
#include "GameCore/City/IInstance.inl"
#include "auto/GameCore/Definition/Building.inl"
#include "GameCore/City/Functions.hpp"
#include "GameCore/BuildingTypes.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/Definitions/GetBuildingDefinitions.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/City/InstanceFounded.inl"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/Unit/IInstance.inl"
#include "GameCore/Unit/Functions.hpp"
#include "GameCore/Player/InstanceID.inl"
#include "GameCore/Player/Functions.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/GameSummary/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/GameSummary/GeneralPlayerDataProvider.hpp"
#include "au/GameCore/GameSummary/GeneralPlayerDataProvider.cpp.h"

namespace GameCore::GameSummary {

} // namespace GameCore::GameSummary

namespace GameCore::GameSummary {

} // namespace GameCore::GameSummary

namespace GameCore::GameSummary {

// Linux XP2 RVA 0x2643710
void GeneralPlayerDataProvider::CollectGameTurnData(GameCore::Game::Instance & game, int iTurn) {
    auto& gameSummary = GetGameSummary();
    auto& repository = gameSummary.EditRepository();
    for (auto& entry2 : GameCore::Game::Religion::Get().GetReligions()) {
        auto& player = game.GetPlayer(entry2.m_eFounder);
        const auto religionObjectId = gameSummary.GetReligionObjectId(entry2.m_eReligion);
        repository.SetDataSetValue("Beliefs", religionObjectId, iTurn, entry2.GetNumBeliefs());
        repository.SetDataSetValue("Followers", religionObjectId, iTurn, player.GetStats().GetNumFollowers(true, false));
        repository.SetDataSetValue("Cities", religionObjectId, iTurn, player.GetStats().GetNumCitiesFollowingReligion(true));
    }
}

// Linux XP2 RVA 0x2643840
void GeneralPlayerDataProvider::CollectPlayerTurnData(GameCore::Player::Instance & player, int turn) {
    auto& gameSummary = GetGameSummary();
    auto& repository = gameSummary.EditRepository();
    const auto iD = player.GetID();
    auto goldBalance = player.GetTreasury().GetGoldBalance();
    auto cultureYield = player.GetCulture().GetCultureYield();
    auto scienceYield = player.GetTechs().GetScienceYield();
    auto faithYield = player.GetReligion().GetFaithYield();
    const auto score = player.GetScore();
    const auto playerObjectId = gameSummary.GetPlayerObjectId(iD);
    repository.SetDataSetValue("Gold", playerObjectId, turn, goldBalance.AsInt());
    repository.SetDataSetValue("Culture", playerObjectId, turn, cultureYield.AsInt());
    repository.SetDataSetValue("Science", playerObjectId, turn, scienceYield.AsInt());
    repository.SetDataSetValue("Faith", playerObjectId, turn, faithYield.AsInt());
    repository.SetDataSetValue("Score", playerObjectId, turn, score);
    repository.SetDataSetValue("BarbariansKilled", playerObjectId, turn, player.GetStats().GetBarbariansKilled());
    repository.SetDataSetValue("BarbarianCampsCleared", playerObjectId, turn, player.GetStats().GetBarbarianCampsCleared());
    repository.SetDataSetValue("CivicsAcquired", playerObjectId, turn, player.GetStats().GetNumCivicsCompleted());
    repository.SetDataSetValue("TechsAcquired", playerObjectId, turn, player.GetStats().GetNumTechsResearched());
    const auto currentGovernment = player.GetCulture().GetCurrentGovernment();
    if (currentGovernment != static_cast<GameCore::GovernmentTypes>(-1)) {
        auto& governmentDefinitions = GameCore::Definitions::GetGovernmentDefinitions();
        auto* at = governmentDefinitions.At(static_cast<unsigned int>(currentGovernment));
        if (at) {
            const auto governmentType = at->GetGovernmentType();
            if (governmentType) {
                auto orCreateDataPoint = repository.GetOrCreateDataPoint("CurrentGovernment", playerObjectId);
                orCreateDataPoint.second->ValueType = repository.PoolString(governmentType);
                auto orCreateDataPoint2 = repository.GetOrCreateDataPoint("GovernmentInUseByType", playerObjectId, governmentType);
                orCreateDataPoint2.second->AdjustValue(1);
            }
        }
    }
    for (auto& citie : player.GetCities()) {
        CollectCityTurnData(citie, turn);
    }
}

// Linux XP2 RVA 0x2643e40
void GeneralPlayerDataProvider::OnBuildingConstructed(const GameCore::City::Instance * city, GameCore::BuildingTypes constructedBuilding, bool originalConstruction) {
    auto& gameSummary = GetGameSummary();
    auto& repository = gameSummary.EditRepository();
    if (originalConstruction && IsValidPlayer(city->GetOwner())) {
        const auto currentGameTurn = GetCurrentGameTurn();
        const auto playerObjectId = gameSummary.GetPlayerObjectId(city->GetOwner());
        const auto cityObjectId = gameSummary.GetCityObjectId(*city);
        auto* at = GameCore::Definitions::GetBuildingDefinitions().At(static_cast<unsigned int>(constructedBuilding));
        const auto isWonder = at->IsIsWonder();
        const auto buildingType = at->GetBuildingType();
        if (isWonder) {
            repository.SetDataPoint("WondersBuiltByType", cityObjectId, buildingType, 1);
        } else {
            repository.SetDataPoint("BuildingsBuiltByType", cityObjectId, buildingType, 1);
        }
        repository.AdjustDataSetValue((isWonder ? "WondersConstructed" : "BuildingsConstructed"), playerObjectId, currentGameTurn, 1);
    }
}

// Linux XP2 RVA 0x2643f50
void GeneralPlayerDataProvider::OnCityBuilt(const GameCore::City::Instance * city) {
    const auto currentGameTurn = GetCurrentGameTurn();
    if (currentGameTurn == city->GetTurnCityFounded() && IsValidPlayer(city->GetOwner())) {
        auto& gameSummary = GetGameSummary();
        auto& repository = gameSummary.EditRepository();
        repository.AdjustDataSetValue("CitiesFounded", gameSummary.GetPlayerObjectId(city->GetOwner()), currentGameTurn, 1);
        repository.SetDataPoint("TurnFounded", gameSummary.GetCityObjectId(*city), currentGameTurn);
    }
}

// Linux XP2 RVA 0x2644010
void GeneralPlayerDataProvider::OnCityConquered(GameCore::PlayerTypes previousOwner, const GameCore::City::Instance * city) {
    auto& gameSummary = GetGameSummary();
    auto& repository = gameSummary.EditRepository();
    const auto currentGameTurn = GetCurrentGameTurn();
    if (IsValidPlayer(city->GetOwner())) repository.AdjustDataSetValue("CitiesConquered", gameSummary.GetPlayerObjectId(city->GetOwner()), currentGameTurn, 1);
    if (IsValidPlayer(previousOwner)) repository.AdjustDataSetValue("CitiesLost", gameSummary.GetPlayerObjectId(previousOwner), currentGameTurn, 1);
}

// Linux XP2 RVA 0x26440d0
void GeneralPlayerDataProvider::OnCityLiberated(GameCore::PlayerTypes liberator, const GameCore::City::Instance * city) {
    if (IsValidPlayer(city->GetOwner())) {
        auto& gameSummary = GetGameSummary();
        auto& repository = gameSummary.EditRepository();
        repository.AdjustDataSetValue("CitiesLost", gameSummary.GetPlayerObjectId(city->GetOwner()), GetCurrentGameTurn(), -1);
    }
}

// Linux XP2 RVA 0x2644150
void GeneralPlayerDataProvider::OnCityRazed(GameCore::PlayerTypes previousOwner, const GameCore::City::Instance * city) {
    if (IsValidPlayer(city->GetOwner())) {
        auto& gameSummary = GetGameSummary();
        auto& repository = gameSummary.EditRepository();
        repository.AdjustDataSetValue("CitiesRazed", gameSummary.GetPlayerObjectId(city->GetOwner()), GetCurrentGameTurn(), 1);
    }
}

// Linux XP2 RVA 0x2644520
void GeneralPlayerDataProvider::OnDistrictConstructed(const GameCore::District::Instance * district) {
    const auto owner = district->GetOwner();
    if (IsValidPlayer(owner)) {
        auto& gameSummary = GetGameSummary();
        auto& repository = gameSummary.EditRepository();
        const auto playerObjectId = gameSummary.GetPlayerObjectId(owner);
        auto& districtDefinitions = GameCore::Definitions::GetDistrictDefinitions();
        auto* value = districtDefinitions.Find(static_cast<unsigned int>(district->GetType()));
        if (value) {
            auto orCreateDataPoint = repository.GetOrCreateDataPoint("DistrictsBuiltByType", playerObjectId, value->GetDistrictType());
            orCreateDataPoint.second->AdjustValue(1);
        }
        repository.AdjustDataSetValue("DistrictsConstructed", playerObjectId, GetCurrentGameTurn(), 1);
    }
}

// Linux XP2 RVA 0x26445f0
void GeneralPlayerDataProvider::OnFindWonder(GameCore::PlayerTypes ePlayer) {
    if (IsValidPlayer(ePlayer)) {
        auto& gameSummary = GetGameSummary();
        auto& repository = gameSummary.EditRepository();
        repository.AdjustDataSetValue("NaturalWondersDiscovered", gameSummary.GetPlayerObjectId(ePlayer), GetCurrentGameTurn(), 1);
    }
}

// Linux XP2 RVA 0x2644660
void GeneralPlayerDataProvider::OnGreatPersonCreated(const GameCore::Unit::Instance * greatPerson) {
    if (IsValidPlayer(greatPerson->GetOwner())) {
        auto& gameSummary = GetGameSummary();
        auto& repository = gameSummary.EditRepository();
        repository.AdjustDataSetValue("GreatPeopleEarned", gameSummary.GetPlayerObjectId(greatPerson->GetOwner()), GetCurrentGameTurn(), 1);
    }
}

// Linux XP2 RVA 0x26446e0
void GeneralPlayerDataProvider::OnNuclearWeaponDetonated(const GameCore::Player::Instance * pPlayer) {
    const auto iD = pPlayer->GetID();
    if (IsValidPlayer(iD)) {
        auto& gameSummary = GetGameSummary();
        auto& repository = gameSummary.EditRepository();
        repository.AdjustDataSetValue("NukesLaunched", gameSummary.GetPlayerObjectId(iD), GetCurrentGameTurn(), 1);
    }
}

// Linux XP2 RVA 0x2644750
void GeneralPlayerDataProvider::OnPlayerTriggerGoodyHut(GameCore::PlayerTypes ePlayer) {
    if (IsValidPlayer(ePlayer)) {
        auto& gameSummary = GetGameSummary();
        auto& repository = gameSummary.EditRepository();
        repository.AdjustDataSetValue("GoodyHutsPopped", gameSummary.GetPlayerObjectId(ePlayer), GetCurrentGameTurn(), 1);
    }
}

// Linux XP2 RVA 0x26447c0
void GeneralPlayerDataProvider::OnReligionFounded(GameCore::PlayerTypes eFounder, GameCore::ReligionTypes eReligion) {
    auto& gameSummary = GetGameSummary();
    auto& repository = gameSummary.EditRepository();
    const auto playerObjectId = gameSummary.GetPlayerObjectId(eFounder);
    const auto religionObjectId = gameSummary.GetReligionObjectId(eReligion);
    auto orCreateDataPoint = repository.GetOrCreateDataPoint("Founder", religionObjectId);
    orCreateDataPoint.second->ValueObjectId = playerObjectId;
    repository.SetDataPoint("TurnFounded", religionObjectId, GetCurrentGameTurn());
    auto* holyCity = GameCore::Context::Globals::GetGame()->GetPlayer(eFounder).GetReligion().GetHolyCity();
    if (holyCity) {
        const auto cityObjectId = gameSummary.GetCityObjectId(*holyCity);
        auto orCreateDataPoint2 = repository.GetOrCreateDataPoint("HolyCity", religionObjectId);
        orCreateDataPoint2.second->ValueObjectId = cityObjectId;
    }
}

// Linux XP2 RVA 0x2644890
void GeneralPlayerDataProvider::OnUnitCreated(const GameCore::Unit::Instance * pUnit) {
    const auto owner = pUnit->GetOwner();
    if (IsValidPlayer(owner)) {
        auto& gameSummary = GetGameSummary();
        auto& repository = gameSummary.EditRepository();
        const auto playerObjectId = gameSummary.GetPlayerObjectId(owner);
        auto& unitDefinitions = GameCore::Definitions::GetUnitDefinitions();
        auto orCreateDataPoint = repository.GetOrCreateDataPoint("UnitsTrainedByType", playerObjectId, unitDefinitions.At(static_cast<unsigned int>(pUnit->GetType()))->GetUnitType());
        orCreateDataPoint.second->AdjustValue(1);
    }
}

// Linux XP2 RVA 0x2644930
void GeneralPlayerDataProvider::OnWarDeclared(const GameCore::Player::Instance * attacker, const GameCore::Player::Instance * defender) {
    auto& gameSummary = GetGameSummary();
    auto& repository = gameSummary.EditRepository();
    const auto currentGameTurn = GetCurrentGameTurn();
    if (attacker) {
        if (IsValidPlayer(attacker->GetID())) repository.AdjustDataSetValue("WarsDeclared", gameSummary.GetPlayerObjectId(attacker->GetID()), currentGameTurn, 1);
    }
    if (defender && IsValidPlayer(defender->GetID())) repository.AdjustDataSetValue("WarsReceived", gameSummary.GetPlayerObjectId(defender->GetID()), currentGameTurn, 1);
}

} // namespace GameCore::GameSummary
