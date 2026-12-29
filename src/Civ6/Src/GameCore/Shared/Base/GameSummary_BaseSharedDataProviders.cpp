#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/ReligionData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Summary.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/GameSummary_NewRepository.parts/Repository.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.parts/Stats.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/ReligionAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.parts/Treasury.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.parts/Government.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/TreasuryAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Definitions/GetGovernmentDefinitions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/GameAttribute.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.parts/Districts.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Population.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceYieldAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/District.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Reconstruction/inc/GameCore/Definitions/GetDistrictDefinitions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceType.inl"
#include "Reconstruction/inc/GameCore/Definitions/GetUnitDefinitions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/Building.inl"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.parts/IInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/Building.auto.inl"
#include "Reconstruction/inc/GameCore/City/Functions.hpp"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Reconstruction/inc/GameCore/Definitions/GetBuildingDefinitions.hpp"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceFounded.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstance.inl"
#include "Reconstruction/inc/GameCore/Unit/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceID.inl"
#include "Reconstruction/inc/GameCore/Player/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Summary.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/GameSummary_BaseSharedDataProviders.h"
#include "au/GameCore/GameSummary/GeneralPlayerDataProvider.cpp.h"

#ifdef _MSC_VER
#include "Reconstruction/src/GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Alive.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Signals.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::GameSummary {

// Windows XP2 RVA 0x626b30
bool GeneralPlayerDataProvider::Initialize(Game::Instance& game) {
    Track(game.GetSignals().OnBuildingConstructed.Subscribe(
        [this](City::Instance* city, BuildingTypes building, int, bool original) {
            OnBuildingConstructed(city, building, original);
        }));
    Track(game.GetSignals().OnCityBuilt.Subscribe(
        [this](City::Instance* city, bool) { OnCityBuilt(city); }));
    Track(game.GetSignals().OnCityConquered.Subscribe(
        [this](PlayerTypes owner, const City::Instance* city) { OnCityConquered(owner, city); }));
    Track(game.GetSignals().OnCityLiberated.Subscribe(
        [this](PlayerTypes owner, const City::Instance* city) { OnCityLiberated(owner, city); }));
    Track(game.GetSignals().OnCityRazed.Subscribe(
        [this](PlayerTypes owner, City::Instance* city) { OnCityRazed(owner, city); }));
    Track(game.GetSignals().OnCombatOccurred.Subscribe(
        [this](const Combat::Results& combat) { OnCombatOccurred(combat); }));
    Track(game.GetSignals().OnDistrictConstructed.Subscribe(
        [this](District::Instance* district, bool original) {
            if (original) OnDistrictConstructed(district);
        }));
    Track(game.GetSignals().OnFindWonder.Subscribe(
        [this](PlayerTypes owner, FeatureTypes, PlotCoord) { OnFindWonder(owner); }));
    Track(game.GetSignals().OnGreatPersonCreated.Subscribe(
        [this](Unit::Instance* unit, GreatPersonIndividualTypes, YieldTypes, int) { OnGreatPersonCreated(unit); }));
    Track(game.GetSignals().OnNuclearWeaponDetonated.Subscribe(
        [this](const Player::Instance* player, const PlotCoord&, WMDTypes) { OnNuclearWeaponDetonated(player); }));
    Track(game.GetSignals().OnPlotTriggerGoodyHut.Subscribe(
        [this](const Map::Plot::Instance* plot, GoodyHutTypes) { OnPlayerTriggerGoodyHut(plot->GetOwner()); }));
    Track(game.GetSignals().OnReligionFounded.Subscribe(
        [this](PlayerTypes player, ReligionTypes religion) { OnReligionFounded(player, religion); }));
    Track(game.GetSignals().OnUnitCreated.Subscribe(
        [this](Unit::Instance* unit, const City::Instance*) { OnUnitCreated(unit); }));
    Track(game.GetSignals().OnUnitTriggerGoodyHut.Subscribe(
        [this](Unit::Instance* unit, GoodyHutTypes) { OnPlayerTriggerGoodyHut(unit->GetOwner()); }));
    Track(game.GetSignals().OnWarDeclared.Subscribe(
        [this](Player::Instance* attacker, Player::Instance* defender, WarTypes, bool) {
            OnWarDeclared(attacker, defender);
        }));
    return true;
}

inline void GeneralPlayerDataProvider::ProvidePlayerData(Player::Instance& player) {
    if (player.IsAlive()) GeneralPlayerDataProvider::CollectPlayerTurnData(player, GetCurrentGameTurn());
}

// Windows XP2 RVA 0x626a90
void GeneralPlayerDataProvider::ProvideData() {
    if (auto* game = Context::Globals::GetGame()) {
        ProvideGameData(*game);
        for (auto* const& player : game->GetPlayerManager().GetWasEverAlive()) {
            if (player && IsValidPlayer(*player)) ProvidePlayerData(*player);
        }
    }
}

// Windows XP2 RVA 0x6286f0
void GeneralPlayerDataProvider::ProvideGameData(Game::Instance& game) {
    GeneralPlayerDataProvider::CollectGameTurnData(game, GetCurrentGameTurn());
    auto& repository = GetGameSummary().EditRepository();
    for (auto* const& government : Definitions::GetGovernmentDefinitions()) {
        repository.AddRulesetType(government->GetGovernmentType(), "KIND_GOVERNMENT",
                                                government->GetName(), nullptr);
    }
    for (auto* const& unit : Definitions::GetUnitDefinitions()) {
        repository.AddRulesetType(unit->GetUnitType(), "KIND_UNIT", unit->GetName(), nullptr);
    }
}

} // namespace GameCore::GameSummary
#endif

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

#ifdef _MSC_VER
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
namespace GameCore {
extern YieldTypes YIELD_PRODUCTION;
extern YieldTypes YIELD_CULTURE;
extern YieldTypes YIELD_FAITH;
extern YieldTypes YIELD_GOLD;
extern YieldTypes YIELD_FOOD;
extern YieldTypes YIELD_SCIENCE;
}
namespace GameCore::GameSummary {

void GeneralPlayerDataProvider::CollectCityTurnData(const GameCore::City::Instance& city, int turn) {
    auto& summary = GetGameSummary();
    auto& repository = summary.EditRepository();
    int id = summary.GetCityObjectId(city);
    int production = city.CalculateYield(YIELD_PRODUCTION, false).Value().AsInt();
    int culture = city.CalculateYield(YIELD_CULTURE, false).Value().AsInt();
    int faith = city.CalculateYield(YIELD_FAITH, false).Value().AsInt();
    int gold = city.CalculateYield(YIELD_GOLD, false).Value().AsInt();
    int food = city.CalculateYield(YIELD_FOOD, false).Value().AsInt();
    int science = city.CalculateYield(YIELD_SCIENCE, false).Value().AsInt();
    repository.SetDataSetValue("Production", id, turn, production);
    repository.SetDataSetValue("Culture", id, turn, culture);
    repository.SetDataSetValue("Faith", id, turn, faith);
    repository.SetDataSetValue("Gold", id, turn, gold);
    repository.SetDataSetValue("Food", id, turn, food);
    repository.SetDataSetValue("Science", id, turn, science);
    repository.SetDataSetValue("Population", id, turn, city.GetPopulation());
    repository.SetDataSetValue("Tourism", id, turn, city.GetCulture().GetTourism());
    repository.SetDataSetValue("BuildingsConstructed", id, turn, city.GetBuildings().GetNumBuildings());
    repository.SetDataSetValue("DistrictsConstructed", id, turn, city.GetDistricts().size());
    repository.SetDataSetValue("WondersConstructed", id, turn, city.GetBuildings().GetNumWonders());
}

} // namespace GameCore::GameSummary
#endif

#ifdef _MSC_VER
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.parts/Results.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.inl"

namespace GameCore::GameSummary {

// Windows XP2 RVA 0x627e30
void GeneralPlayerDataProvider::OnCombatOccurred(const Combat::Results& combat) {
    auto& summary = GetGameSummary();
    auto& repository = summary.EditRepository();
    const auto turn = GetCurrentGameTurn();
    const auto* attacker = combat.GetUnit(Combat::MEMBER_ATTACKER);
    const auto* defender = combat.GetUnit(Combat::MEMBER_DEFENDER);
    int attackerId = 0;
    int defenderId = 0;
    const auto* attackingMember = combat.GetCombatMember(Combat::MEMBER_ATTACKER);
    if (attackingMember && IsValidPlayer(attackingMember->GetPlayer())) {
        attackerId = summary.GetPlayerObjectId(attackingMember->GetPlayer());
        repository.AdjustDataSetValue("Combats", attackerId, turn, 1);
    }
    const auto* defendingMember = combat.GetCombatMember(Combat::MEMBER_DEFENDER);
    if (defendingMember && IsValidPlayer(defendingMember->GetPlayer())) {
        defenderId = summary.GetPlayerObjectId(defendingMember->GetPlayer());
        repository.AdjustDataSetValue("Combats", defenderId, turn, 1);
    }
    auto unitType = [](const Unit::Instance* unit) {
        auto& definitions = Definitions::GetUnitDefinitions();
        return definitions.At(static_cast<unsigned>(unit->GetType()))->GetUnitType();
    };
    if (attacker && attacker->IsDead()) {
        if (attackerId) {
            auto point = repository.GetOrCreateDataPoint("UnitsLostByType", attackerId, unitType(attacker));
            point.second->AdjustValue(1);
            repository.AdjustDataSetValue("UnitsLost", attackerId, turn, 1);
        }
        if (defenderId) repository.AdjustDataSetValue("UnitsKilled", defenderId, turn, 1);
    }
    if (defender && defender->IsDead()) {
        if (defenderId) {
            auto point = repository.GetOrCreateDataPoint("UnitsLostByType", defenderId, unitType(defender));
            point.second->AdjustValue(1);
            repository.AdjustDataSetValue("UnitsLost", defenderId, turn, 1);
        }
        if (attackerId) repository.AdjustDataSetValue("UnitsKilled", attackerId, turn, 1);
    }
    // XP2 records the surviving unit's type for the killer's breakdown.
    if (attacker && defender) {
        if (defenderId && attacker->IsDead()) {
            auto point = repository.GetOrCreateDataPoint("UnitsKilledByType", defenderId, unitType(defender));
            point.second->AdjustValue(1);
        }
        if (attackerId && defender->IsDead()) {
            auto point = repository.GetOrCreateDataPoint("UnitsKilledByType", attackerId, unitType(attacker));
            point.second->AdjustValue(1);
        }
    }
}

} // namespace GameCore::GameSummary
#endif
