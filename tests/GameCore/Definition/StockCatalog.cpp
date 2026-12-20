#include "GameCore/Definition/Building_XP2.hpp"
#include "StockCatalog.hpp"
#include "GameCore/Game/Capabilities/Manager.hpp"
#include "DefinitionContext.hpp"
#include "Database/Sqlite.hpp"
#include "GameCore/Definition/PropertyManagerAccessor.hpp"
#include "GameCore/Definition/BoostName.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Building_YieldChange.hpp"
#include "GameCore/Definition/CivicRandomCost.hpp"
#include "GameCore/Definition/Civic_XP2.hpp"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Feature_Remove.hpp"
#include "GameCore/Definition/GovernmentTier.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/TechnologyRandomCost.hpp"
#include "GameCore/Definition/Technology_XP2.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Player/Culture/Policies.hpp"
#include "GameCore/Player/Resources.hpp"
#include "GameCore/Player/Processor.hpp"

#include <iostream>
#include <stdexcept>
#include <string_view>

extern "C" {
int sqlite3_open_v2(const char*, sqlite3**, int, const char*);
int sqlite3_close(sqlite3*);
}

namespace Simulation::Test {
namespace {
using GameCore::Definition::Repository;

void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

void check_tables(Database::SQLiteConnection& db, const Repository& repo) {
    unsigned tables = 0, rows = 0;
    auto compare = [&](const char* sql, unsigned count) {
        std::unique_ptr<Database::IDatabaseQuery1> query(db.Query(sql, -1));
        check(query && query->Step() && query->GetInt(0) == static_cast<int>(count), sql);
        ++tables;
        rows += count;
    };
#define CHECK_COLLECTION(Row, Offset, Table) \
    compare("SELECT count(*) FROM " #Table, repo.Get##Row##Definitions().GetCount());
#include "Collections.inc"
#undef CHECK_COLLECTION
    check(tables == 324 && rows == 19956, "batch 8258 catalog totals");
}

void check_properties(Database::SQLiteConnection& db, const Repository& repo) {
    std::unique_ptr<Database::IDatabaseQuery1> query(db.Query(
        "SELECT Type, Name, Value FROM TypeProperties ORDER BY rowid", -1));
    check(query != nullptr, "TypeProperties query");
    GameCore::Definition::PropertyManager keys;
    const auto key = keys.RegisterKey("CityStateCategory");
    unsigned count = 0;
    while (query->Step()) {
        const auto* civ = repo.GetCivilizationDefinitions().Find(query->GetText(0));
        const auto* value = civ ? civ->FindProperty(key) : nullptr;
        check(std::string_view(query->GetText(1)) == "CityStateCategory" &&
              value && value->AsString() && std::string_view(value->AsString()) == query->GetText(2),
              query->GetText(0));
        ++count;
    }
    check(count == 30, "batch 8258 city-state properties");
}

void check_boosts(Database::SQLiteConnection& db, const Repository& repo) {
    std::unique_ptr<Database::IDatabaseQuery1> query(db.Query(
        "SELECT rowid, TechnologyType, CivicType, Unit1Type, Unit2Type, Boost, NumItems, "
        "BoostClass, BoostingTechType, BoostingCivicType, BuildingType, DistrictType, "
        "ImprovementType, ResourceType, GovernmentTierType "
        "FROM Boosts ORDER BY rowid", -1));
    check(query != nullptr, "Boosts query");
    const auto& techs = repo.GetTechnologyDefinitions();
    const auto& civics = repo.GetCivicDefinitions();
    std::vector<std::vector<int>> tech_links(techs.size()), civic_links(civics.size());
    auto resolve = [&](const auto& collection, int column) {
        const auto* type = query->GetText(column);
        if (!type) return -1;
        const auto* row = collection.Find(type);
        for (unsigned i = 0; i < collection.size(); ++i)
            if (collection.At(i) == row) return static_cast<int>(i);
        throw std::runtime_error(type);
    };
    int index = 0;
    while (query->Step()) {
        const auto* boost = repo.GetBoostDefinitions().At(index);
        const auto tech = resolve(techs, 1);
        const auto civic = resolve(civics, 2);
        check(boost && boost->GetDatabaseRowId() == query->GetInt(0) &&
              boost->GetTechnologyReference() == tech && boost->GetCivicReference() == civic &&
              boost->GetUnit1Reference() == resolve(repo.GetUnitDefinitions(), 3) &&
              boost->GetUnit2Reference() == resolve(repo.GetUnitDefinitions(), 4) &&
              boost->GetBoost() == query->GetInt(5) && boost->GetNumItems() == query->GetInt(6) &&
              boost->GetBoostReference() == resolve(repo.GetBoostNameDefinitions(), 7) &&
              boost->GetBoostingTechReference() == resolve(techs, 8) &&
              boost->GetBoostingCivicReference() == resolve(civics, 9) &&
              boost->GetBuildingReference() == resolve(repo.GetBuildingDefinitions(), 10) &&
              boost->GetDistrictReference() == resolve(repo.GetDistrictDefinitions(), 11) &&
              boost->GetImprovementReference() == resolve(repo.GetImprovementDefinitions(), 12) &&
              boost->GetResourceReference() == resolve(repo.GetResourceDefinitions(), 13) &&
              boost->GetGovernmentTierReference() == resolve(repo.GetGovernmentTierDefinitions(), 14),
              "Boosts row and reference indices");
        if (tech >= 0) tech_links.at(tech).push_back(index);
        if (civic >= 0) civic_links.at(civic).push_back(index);
        ++index;
    }
    check(index == 126, "batch 8258 boost count");
    for (const auto& tech : techs)
        check(tech->GetBoostCollectionReference() == tech_links.at(tech->GetCollectionIndex()),
              tech->GetTechnologyType());
    for (const auto& civic : civics)
        check(civic->GetBoostCollectionRef() == civic_links.at(civic->GetCollectionIndex()),
              civic->GetCivicType());
}

template<class Collection>
const auto& named(const Collection& rows, const char* name) {
    const auto* row = rows.Find(name);
    check(row != nullptr, name);
    return *row;
}

void check_rules(const Repository& repo) {
    const auto& granary = named(repo.GetBuildingDefinitions(), "BUILDING_GRANARY");
    const auto& center = named(repo.GetDistrictDefinitions(), "DISTRICT_CITY_CENTER");
    const auto& techs = repo.GetTechnologyDefinitions();
    check(granary.GetCost() == 65 && granary.GetHousing() == 2 &&
          granary.GetPrereqDistrictReference() == &center &&
          center.GetBuildingCollectionReference().Contains(&granary) &&
          granary.GetPrereqTechReference() == &named(techs, "TECH_POTTERY"), "Granary prerequisites");
    const auto& yields = granary.GetYieldChanges();
    check(yields.GetCount() == 1 && yields.At(0)->GetYieldChange() == 1 &&
          yields.At(0)->GetYieldReference() == &named(repo.GetYieldDefinitions(), "YIELD_FOOD"),
          "Granary food");
    const auto& iron = named(repo.GetResourceDefinitions(), "RESOURCE_IRON");
    const auto& sword = named(repo.GetUnitDefinitions(), "UNIT_SWORDSMAN");
    check(iron.GetPrereqTechReference() == &named(techs, "TECH_BRONZE_WORKING") &&
          sword.GetCost() == 90 && sword.GetCombat() == 35 &&
          sword.GetPrereqTechReference() == &named(techs, "TECH_IRON_WORKING") &&
          sword.GetStrategicResourceReference() == &iron, "Iron revelation and Swordsman training");

    const auto& coal = named(repo.GetResourceDefinitions(), "RESOURCE_COAL");
    const auto& fuel = named(repo.GetResource_ConsumptionDefinitions(), "RESOURCE_COAL");
    const auto& plant = named(repo.GetBuilding_XP2Definitions(), "BUILDING_COAL_POWER_PLANT");
    check(fuel.GetResourceReference() == &coal && fuel.GetCO2perkWh() == 820 &&
          fuel.GetPowerProvided() == 4 && fuel.GetStockpileCap() == 50 &&
          plant.GetResourceTypeConvertedToPowerReference() == &coal, "Coal power");
    const auto& jungle = named(repo.GetFeatureDefinitions(), "FEATURE_JUNGLE");
    const auto& remove = jungle.GetFeatureRemoveCollection();
    check(remove.GetCount() == 2 && remove.At(0)->GetYield() == 10 && remove.At(1)->GetYield() == 10 &&
          remove.At(0)->GetYieldReference() == &named(repo.GetYieldDefinitions(), "YIELD_PRODUCTION") &&
          remove.At(1)->GetYieldReference() == &named(repo.GetYieldDefinitions(), "YIELD_FOOD"),
          "Rainforest removal yield order");
    const auto& rail = named(repo.GetRoute_XP2Definitions(), "ROUTE_RAILROAD");
    check(rail.IsBuildOnlyWithUnit() && rail.GetBuildWithUnitChargeCost() == 0 &&
          rail.GetPrereqTechReference() == &named(techs, "TECH_STEAM_POWER"), "Railroad");
    const auto& autocracy = named(repo.GetGovernmentDefinitions(), "GOVERNMENT_AUTOCRACY");
    check(autocracy.GetInfluencePointsPerTurn() == 3 &&
          autocracy.GetPrereqCivicReference() == &named(repo.GetCivicDefinitions(), "CIVIC_POLITICAL_PHILOSOPHY"),
          "Autocracy");
    const auto& speed = named(repo.GetGameSpeedDefinitions(), "GAMESPEED_STANDARD");
    check(speed.GetCostMultiplier() == 100 && speed.GetCivicUnlockPerTurnDrop() == 10,
          "Standard speed");
    const auto& segment = named(repo.GetTurnSegmentDefinitions(), "TURNSEG_SINGLEPLAYER");
    check(segment.IsAllowStrategicCommands() && segment.IsAllowTacticalCommands() &&
          segment.GetTimeLimit_Base() == 30 && segment.GetTimeLimit_PerCity() == 10 &&
          segment.GetTimeLimit_PerUnit() == 5, "Single-player turn segment");
}

// Adapt the repository's grouped references and XP2 extensions to the graph test's
// simulator views. The links still point at the original repository definitions.
void research_inputs(const Repository& repo, GameCore::Game::Techs& techs, GameCore::Game::Culture& culture) {
    for (const auto& era : repo.GetEraDefinitions()) {
        auto& t = techs.eras.emplace_back(era->GetChronologyIndex());
        for (const auto* tech : era->GetTechCollectionReference())
            t.technologies.push_back(tech->GetCollectionIndex());
        auto& c = culture.eras.emplace_back(era->GetChronologyIndex());
        for (const auto* civic : era->GetCivicCollectionReference())
            c.civics.push_back(civic->GetCollectionIndex());
    }
    auto copy = [](const auto& rows, const auto& extensions, auto& definitions) {
        for (const auto& row : rows) {
            auto& def = definitions.emplace_back(*row);
            if (const auto* ext = extensions.Find(row->GetTypeHash())) {
                def.hidden_until_prereq_complete = ext->IsHiddenUntilPrereqComplete();
                def.random_prereqs = ext->IsRandomPrereqs();
            }
        }
    };
    copy(repo.GetTechnologyDefinitions(), repo.GetTechnology_XP2Definitions(), techs.definitions);
    copy(repo.GetCivicDefinitions(), repo.GetCivic_XP2Definitions(), culture.definitions);
    for (const auto& option : repo.GetTechnologyRandomCostDefinitions()) {
        const auto* tech = option->GetTechnologyReference();
        check(tech != nullptr, "technology random cost");
        techs.definitions.at(tech->GetCollectionIndex()).random_costs.push_back(option->GetCost());
    }
    for (const auto& option : repo.GetCivicRandomCostDefinitions()) {
        const auto* civic = option->GetCivicReference();
        check(civic != nullptr, "civic random cost");
        culture.definitions.at(civic->GetCollectionIndex()).random_costs.push_back(option->GetCost());
    }
}
} // namespace

std::unique_ptr<Repository> stock_catalog(const char* path, GameCore::Game::Techs& techs,
                                          GameCore::Game::Culture& culture) {
    sqlite3* raw = nullptr;
    constexpr int read_only = 1;
    const auto rc = sqlite3_open_v2(path, &raw, read_only, nullptr);
    std::unique_ptr<sqlite3, decltype(&sqlite3_close)> db(raw, sqlite3_close);
    check(rc == 0, "open stock gameplay database");
    DefinitionContext fixture;
    auto& context = fixture.context;
    auto connection = std::make_unique<Database::SQLiteConnection>(db.get());
    auto& gameplay = *connection;
    context.Initialize(nullptr, std::move(connection));
    context.LoadCatalogs();
    check(context.indices.yield_count == 6 && context.indices.yield_types.food == 0 &&
          context.indices.yield_types.faith == 5, "stock yield indices");
    check(context.GetCapabilities()->HasCapability("CAPABILITY_CIVICS") &&
          context.GetTags()->HasTag("REQUIREMENT_PLAYER_IS_SUZERAIN", "INFLUENCE_REQUIREMENT"),
          "stock capability and tag catalogs");
    check_tables(gameplay, *context.GetDefinitions());
    check_properties(gameplay, *context.GetDefinitions());
    check_boosts(gameplay, *context.GetDefinitions());
    auto repo = std::move(context.m_pkDefinitions);
    context.ShutdownGame();
    context.Uninitialize();
    check(sqlite3_close(db.release()) == 0, "repository retained SQLite statements");
    check_rules(*repo);
    research_inputs(*repo, techs, culture);
    std::cerr << "Checked 324 XP2 collections, 19,956 rows, 126 boosts and 30 city-state properties\n";
    return repo;
}
} // namespace Simulation::Test
