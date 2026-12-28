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

namespace GameCore::GameSummary {

} // namespace GameCore::GameSummary

namespace GameCore::GameSummary {

// Linux XP2 RVA 0x2643e40
void GeneralPlayerDataProvider::OnBuildingConstructed(const GameCore::City::Instance * city, GameCore::BuildingTypes constructedBuilding, bool originalConstruction) {
    auto& gameSummary = GetGameSummary();
    auto& repository = gameSummary.EditRepository();
    if (originalConstruction) {
        if (IsValidPlayer(city->GetOwner())) {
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
            return;
        }
        return;
    }
}

// Linux XP2 RVA 0x2643f50
void GeneralPlayerDataProvider::OnCityBuilt(const GameCore::City::Instance * city) {
    const auto currentGameTurn = GetCurrentGameTurn();
    if (currentGameTurn == city->GetTurnCityFounded()) {
        if (IsValidPlayer(city->GetOwner())) {
            auto& gameSummary = GetGameSummary();
            auto& repository = gameSummary.EditRepository();
            repository.AdjustDataSetValue("CitiesFounded", gameSummary.GetPlayerObjectId(city->GetOwner()), currentGameTurn, 1);
            repository.SetDataPoint("TurnFounded", gameSummary.GetCityObjectId(*city), currentGameTurn);
            return;
        }
        return;
    }
}

// Linux XP2 RVA 0x2644010
void GeneralPlayerDataProvider::OnCityConquered(GameCore::PlayerTypes previousOwner, const GameCore::City::Instance * city) {
    auto& gameSummary = GetGameSummary();
    auto& repository = gameSummary.EditRepository();
    const auto currentGameTurn = GetCurrentGameTurn();
    if (IsValidPlayer(city->GetOwner())) repository.AdjustDataSetValue("CitiesConquered", gameSummary.GetPlayerObjectId(city->GetOwner()), currentGameTurn, 1);
    if (IsValidPlayer(previousOwner)) {
        repository.AdjustDataSetValue("CitiesLost", gameSummary.GetPlayerObjectId(previousOwner), currentGameTurn, 1);
        return;
    }
}

// Linux XP2 RVA 0x26440d0
void GeneralPlayerDataProvider::OnCityLiberated(GameCore::PlayerTypes liberator, const GameCore::City::Instance * city) {
    if (IsValidPlayer(city->GetOwner())) {
        auto& gameSummary = GetGameSummary();
        auto& repository = gameSummary.EditRepository();
        repository.AdjustDataSetValue("CitiesLost", gameSummary.GetPlayerObjectId(city->GetOwner()), GetCurrentGameTurn(), -1);
        return;
    }
}

// Linux XP2 RVA 0x26445f0
void GeneralPlayerDataProvider::OnFindWonder(GameCore::PlayerTypes ePlayer) {
    if (IsValidPlayer(ePlayer)) {
        auto& gameSummary = GetGameSummary();
        auto& repository = gameSummary.EditRepository();
        repository.AdjustDataSetValue("NaturalWondersDiscovered", gameSummary.GetPlayerObjectId(ePlayer), GetCurrentGameTurn(), 1);
        return;
    }
}

// Linux XP2 RVA 0x2644660
void GeneralPlayerDataProvider::OnGreatPersonCreated(const GameCore::Unit::Instance * greatPerson) {
    if (IsValidPlayer(greatPerson->GetOwner())) {
        auto& gameSummary = GetGameSummary();
        auto& repository = gameSummary.EditRepository();
        repository.AdjustDataSetValue("GreatPeopleEarned", gameSummary.GetPlayerObjectId(greatPerson->GetOwner()), GetCurrentGameTurn(), 1);
        return;
    }
}

// Linux XP2 RVA 0x26446e0
void GeneralPlayerDataProvider::OnNuclearWeaponDetonated(const GameCore::Player::Instance * pPlayer) {
    const auto iD = pPlayer->GetID();
    if (IsValidPlayer(iD)) {
        auto& gameSummary = GetGameSummary();
        auto& repository = gameSummary.EditRepository();
        repository.AdjustDataSetValue("NukesLaunched", gameSummary.GetPlayerObjectId(iD), GetCurrentGameTurn(), 1);
        return;
    }
}

// Linux XP2 RVA 0x2644750
void GeneralPlayerDataProvider::OnPlayerTriggerGoodyHut(GameCore::PlayerTypes ePlayer) {
    if (IsValidPlayer(ePlayer)) {
        auto& gameSummary = GetGameSummary();
        auto& repository = gameSummary.EditRepository();
        repository.AdjustDataSetValue("GoodyHutsPopped", gameSummary.GetPlayerObjectId(ePlayer), GetCurrentGameTurn(), 1);
        return;
    }
}

} // namespace GameCore::GameSummary
