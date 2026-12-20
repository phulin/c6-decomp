#include "Simulation/PlotYield/DistrictState.hpp"
#include "GameCore/Definition/TerrainTerrainClassesPropertyBuilder.hpp"
#include "GameCore/Definition/TerrainClass.hpp"
#include "PlotRows.hpp"
#include "PlayerAmountEffectFixture.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "GameCore/City/Citizens.hpp"
#include "GameCore/City/Growth.hpp"
#include "GameCore/Definition/Building_XP2.hpp"
#include "GameCore/Definition/Project.hpp"
#include "ResearchFixture.hpp"
#include "Simulation/Components/Context.hpp"
#include "Simulation/Components/Game.hpp"
#include "GameCore/AI/CityKnowledge.hpp"
#include "GameCore/AI/CultureAi.hpp"
#include "GameCore/City/CulturalIdentity.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/Military.hpp"
#include "GameCore/Game/Eras.hpp"
#include "DefinitionContext.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Unit_XP2.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Quests/Upkeep.hpp"
#include "GameCore/Unit/Activation.hpp"
#include "GameCore/Definition/Feature_Remove.hpp"
#include "GameCore/Map/River/Manager.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Cache/Map/Plot/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameEffects/PlotYieldData.hpp"
#include "Simulation/PlotYield/PlotEffects.hpp"
#include "Simulation/PlotYield/WorkerQuery.hpp"
#include "GameEffects/Effects/Player.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Definition/Feature_AdjacentYield.hpp"
#include "GameCore/Definition/Feature_YieldChange.hpp"
#include "GameCore/Definition/Improvement_ValidResource.hpp"
#include "GameCore/Definition/Resource_Harvest.hpp"
#include "GameCore/Definition/Resource_YieldChange.hpp"
#include "GameCore/Definition/Terrain_YieldChange.hpp"
#include "GameCore/Definition/Yield.hpp"

#include <iostream>
#include <limits>
#include <stdexcept>

namespace {
using Q8 = FixedPointT<8>;
using namespace Simulation::PlotYield;
constexpr auto limit = std::numeric_limits<Index>::max();
constexpr auto low = std::numeric_limits<Index>::min();
constexpr YieldTypes types{0, 1, 2, 3, 4, 5};

void Check(bool value, const char* label) {
    if (!value) {
        throw std::runtime_error(label);
    }
}

void CheckGreatWorkValues() {
    using Work = GameCore::GreatWorkListIndex;
    constexpr int cutoff = 5000 * 256;
    constexpr int missing = 100000 * 256;
    Simulation::Test::DefinitionContext context;
    context.context.m_pkDefinitions = std::make_unique<GameCore::Definition::Repository>();
    GameCore::Player::Instance player;
    player.id = 4;
    GameCore::AI::GrandStrategic strategic;
    strategic.bind(player);
    GameCore::AI::CultureAi ai;
    player.culture_ai = &ai;
    Check(&player.GetCultureAI() == &ai && &std::as_const(player).GetCultureAI() == &ai,
          "both player accessors borrow the same Culture AI");
    auto& manager = player.GetCultureAI().greatWorkManager();
    manager.Initialize(&player);
    auto& working = manager.workingGreatWorkValues();
    working.push_back(Q8::FromRaw(-129));
    working.push_back(Q8::FromRaw(cutoff));
    working.push_back(Q8::FromRaw(cutoff + 1));
    Check(manager.GetGreatWorkValue(Work{0}).raw == missing, "unpublished work is missing");
    manager.DoTurnActivate();
    working[0].raw = 42;
    Check(manager.GetGreatWorkValue(Work{-1}).raw == missing &&
          manager.GetGreatWorkValue(Work{3}).raw == missing &&
          manager.GetGreatWorkValue(Work{0}).raw == -129,
          "published work snapshot and signed index bounds");
    Check(ai.GetGreatWorkValue(Work{1}, false).raw == cutoff &&
          ai.GetGreatWorkValue(Work{2}, false).raw == 0 &&
          ai.GetGreatWorkValue(Work{2}, true).raw == cutoff + 1 &&
          ai.GetGreatWorkValue(Work{-1}, false).raw == 0 &&
          ai.GetGreatWorkValue(Work{-1}, true).raw == missing,
          "only foreign works strictly over 5000 are suppressed");

    GameCore::AI::ValueManager defs{types};
    defs.yields.resize(6);
    GameCore::AI::CityKnowledge city;
    city.m_expectedYield.resize(6);
    city.m_id = {GameCore::PlayerTypes{3}, 12};
    city.m_greatWorksInCity = {Work{0}, Work{2}, Work{1}, Work{3}, Work{0}};
    GameCore::Player::CulturalIdentity identity;
    identity.id = player.id;
    Simulation::Identity::Context world;
    world.alive = {&identity, 1};
    Check(defs.CityValue(city, &player, {}, world).raw == cutoff - 258,
          "foreign city counts repeated and fractional works, skips missing and expensive works");
    city.m_id = {GameCore::PlayerTypes{4}, 12};
    Check(defs.CityValue(city, &player, {}, world).raw == 2 * cutoff + 1 + missing - 258,
          "owned city retains expensive and missing work values");
    working.resize(1);
    manager.DoTurnActivate();
    Check(manager.GetGreatWorkValue(Work{0}).raw == 42 && manager.GetGreatWorkValue(Work{1}).raw == missing,
          "activation replaces the snapshot including the old tail");
    GameCore::Context::Globals::ms_pkCurrentContext = nullptr;
}

void CheckResourceValues() {
    namespace rows = GameCore::Definitions;
    using namespace GameCore::Definition;
    constexpr Q8 one{1}, rate{2};
    GameCore::AI::ValueManager defs{types};
    GameCore::Player::Instance minor;
    minor.id = 4;
    minor.era = 0;
    Check(defs.GainResourceValue(minor, GameCore::ResourceTypes{-1}, 1, rate, 0, 100).raw == 0, "no resource before upkeep");

    Simulation::Test::DefinitionContext context;
    context.context.m_pkDefinitions = std::make_unique<Repository>();
    auto& weights = const_cast<PseudoYieldCollection&>(rows::GetPseudoYieldDefinitions());
    auto add_weight = [&](const char* name, float weight) {
        auto row = std::make_unique<PseudoYield>();
        row->SetCollectionIndex(weights.GetCount());
        row->SetPseudoYieldType(name);
        row->SetDefaultValue(weight);
        weights.push_back(std::move(row));
    };
    add_weight("PSEUDOYIELD_RESOURCE_LUXURY", 1.0f);
    add_weight("PSEUDOYIELD_DIPLOMATIC_BONUS", 1.0f);
    add_weight("PSEUDOYIELD_CITY_BASE", 0.6f);
    Check(defs.PseudoYieldIndex("PSEUDOYIELD_CITY_BASE") == 2 && defs.PseudoYieldIndex("missing") == -1 &&
          defs.NormalizePseudoYields(one, GameCore::PseudoYieldTypes{-1}, &minor, GameCore::PlayerTypes{1}).raw == 0 &&
          defs.NormalizePseudoYields(one, GameCore::PseudoYieldTypes{3}, nullptr, GameCore::PlayerTypes{-1}).raw == 0, "pseudo yield repository indices");
    GameCore::AI::GrandStrategic strategic;
    GameCore::AI::Military military;
    strategic.bind(minor);
    minor.military_ai = &military;
    military.bind(minor);
    strategic.GetPseudoyieldPriorityBoosts().assign(3, {});
    strategic.GetPseudoyieldPriorityBoosts()[2] = Q8::FromRaw(64);
    strategic.pseudoYieldAdjustments().assign(3, {});
    strategic.pseudoYieldAdjustments()[2] = Q8::FromRaw(32);
    military.pseudoYieldPreferences() = {{}, {}, Q8::FromRaw(32)};
    Check(strategic.PseudoYieldBonus(GameCore::PseudoYieldTypes{2}).raw == 128 &&
          military.PseudoYieldBonus(GameCore::PseudoYieldTypes{2}).raw == 32, "bound AI priorities");
    Check(defs.NormalizePseudoYields(Q8::FromRaw(-257), GameCore::PseudoYieldTypes{2}, nullptr, GameCore::PlayerTypes{1}).raw == -154 &&
          defs.NormalizePseudoYields(Q8::FromRaw(-257), GameCore::PseudoYieldTypes{2}, &minor, GameCore::PlayerTypes{1}).raw == -230,
          "float truncation and weighted product before initial amount");
    Check(defs.NormalizePseudoYields(one, GameCore::PseudoYieldTypes{1}, &minor, GameCore::PlayerTypes{7}) == one, "missing diplomatic component");
    strategic.pseudoYieldAdjustments()[1].raw = -512;
    Check(strategic.PseudoYieldBonus(GameCore::PseudoYieldTypes{1}).raw == -256,
          "strategic lower bound before diplomacy");

    Check(defs.DiscountIncomeStream(one, rate, -1).raw == 0 &&
          defs.DiscountIncomeStream(one, rate, 0) == one &&
          defs.DiscountIncomeStream(one, {}, 3).raw == 768 &&
          defs.DiscountIncomeStream(one, Q8{50}, 1).raw == 655 &&
          defs.DiscountIncomeStream(one, rate, 640).raw == 16384, "income boundaries and perpetuity");
    Check(defs.DiscountIncomeStream(Q8::FromRaw(-257), Q8::FromRaw(2579), 17).raw == -2027 &&
          defs.DiscountIncomeStream(one, Q8::FromRaw(100), 400).raw == 56661 &&
          defs.DiscountIncomeStream(one, Q8::FromRaw(100), 401).raw == 56661,
          "fractional percentage terms, signed income and finite series cap");
    Check(defs.DiscountFixedAmount(one, rate, -1).raw == 0 &&
          defs.DiscountFixedAmount(one, rate, 0) == one &&
          defs.DiscountFixedAmount(one, Q8{10}, 3).raw == 200 &&
          defs.DiscountTimedIncomeStream(one, Q8{10}, 3, 3).raw == 200 &&
          defs.DiscountTimedIncomeStream(one, rate, 0, 100).raw == 10578 &&
          defs.DiscountTimedIncomeStream(one, rate, 100, 0).raw == -10578, "discount stream endpoints");

    auto& catalog = const_cast<ResourceCollection&>(rows::GetResourceDefinitions());
    auto addResource = [&](const char* category) -> Resource& {
        auto row = std::make_unique<Resource>();
        row->SetCollectionIndex(catalog.GetCount());
        row->SetResourceClassType(category);
        auto& result = *row;
        catalog.push_back(std::move(row));
        return result;
    };
    addResource("RESOURCECLASS_BONUS");
    addResource("RESOURCECLASS_LUXURY");
    auto& iron = addResource("RESOURCECLASS_STRATEGIC");
    GameCore::Game::Techs science_rules;
    GameCore::Player::Techs techs{science_rules};
    GameCore::Game::Culture civic_rules;
    GameCore::Player::Culture civics{civic_rules};
    GameCore::Player::Influence influence;
    GameCore::Player::Treasury treasury{4};
    GameCore::Player::Resources stock{Simulation::Economic{100}, {std::nullopt, std::nullopt,
        GameCore::Definition::Resource_Consumption{true, 0, 0, 10}}};
    Simulation::PlayerUpkeep upkeep{science_rules, techs, treasury, civic_rules, civics, influence, stock};
    minor.upkeep = &upkeep;
    Check(defs.GainResourceValue(minor, GameCore::ResourceTypes{0}, 1, rate, 0, 100).raw == 0 &&
          defs.GainResourceValue(minor, GameCore::ResourceTypes{1}, 1, rate, 0, 100).raw == 10578,
          "city resource gain over one hundred turns");
    stock.ChangeBannedResource(1, 1);
    Check(defs.GainResourceValue(minor, GameCore::ResourceTypes{1}, 1, rate, 0, 100).raw == 0, "banned luxury");
    stock.ChangeBannedResource(1, -1);
    stock.Stock()[1].amounts[0] = 2;
    Check(defs.GainResourceValue(minor, GameCore::ResourceTypes{1}, -1, rate, 0, 100).raw == -10578 &&
          defs.GainResourceValue(minor, GameCore::ResourceTypes{1}, 1, {}, 0, 250).raw == 200 * 256,
          "duplicate luxury loss and positive cap");

    auto era = std::make_unique<Era>();
    era->SetChronologyIndex(2);
    const_cast<EraCollection&>(rows::GetEraDefinitions()).push_back(std::move(era));
    add_weight("PSEUDOYIELD_DISTRICT", 1.0f);
    strategic.GetPseudoyieldPriorityBoosts().push_back({});
    strategic.pseudoYieldAdjustments().push_back(Q8{-2});
    military.pseudoYieldPreferences().push_back({});
    Check(defs.NormalizePseudoYields(one, GameCore::PseudoYieldTypes{3}, &minor, GameCore::PlayerTypes{-1}) == one, "district chronology after floor");
    add_weight("PSEUDOYIELD_GPP_GENERAL", 1.0f);
    add_weight("PSEUDOYIELD_GPP_SCIENTIST", 1.0f);
    add_weight("PSEUDOYIELD_GPP_MUSICIAN", 1.0f);
    add_weight("PSEUDOYIELD_GOLDENAGE_POINT", 0.5f);
    military.pseudoYieldPreferences().resize(weights.GetCount());
    strategic.pseudoYieldAdjustments().push_back(Q8{-2});
    strategic.pseudoYieldAdjustments().push_back({});
    strategic.pseudoYieldAdjustments().push_back({});
    strategic.pseudoYieldAdjustments().push_back(Q8::FromRaw(128));
    GameCore::Game::GreatPeople people;
    Simulation::Score::Eras scores;
    scores.current.resize(5);
    Simulation::Components::Context components;
    Simulation::Components::Game registry(components, {});
    registry.AddComponent(std::make_unique<GameCore::Game::Eras>(context.game, people, science_rules, civic_rules, scores), "GameEras");
    registry.eras_index = 0;
    auto& eras = *GameCore::Game::Eras::Edit(registry);
    minor.game = &context.game;
    context.game.components = &registry;
    eras.ChangePlayerEraScorePerGreatPersonEarned(4, 2);
    eras.ChangePlayerEraScorePerGreatPersonEarned(0, 10);
    Check(strategic.PseudoYieldBonus(GameCore::PseudoYieldTypes{4}).raw == 128 &&
          strategic.PseudoYieldBonus(GameCore::PseudoYieldTypes{5}).raw == 384 &&
          strategic.PseudoYieldBonus(GameCore::PseudoYieldTypes{6}).raw == 384 &&
          strategic.PseudoYieldBonus(GameCore::PseudoYieldTypes{7}).raw == 128,
          "inclusive GPP range adds owner era score through weighted golden age after the floor");
    context.game.components = nullptr;
    Check(strategic.PseudoYieldBonus(GameCore::PseudoYieldTypes{4}).raw == -256,
          "registry removal drops the era score");
    minor.game = nullptr;
    Unit unit;
    unit.SetCollectionIndex(9);
    unit.SetUnitType("UNIT_TEST");
    auto expansion = std::make_unique<Unit_XP2>();
    expansion->SetUnitType("UNIT_TEST");
    expansion->SetResourceCost(10);
    expansion->SetResourceMaintenanceAmount(1);
    const_cast<Unit_XP2Collection&>(rows::GetUnit_XP2Definitions()).push_back(std::move(expansion));
    iron.strategic_unit_collection.push_back(&unit);
    GameCore::Definition::Project project{};
    iron.resource_project_collection.push_back(&project);
    Check(iron.GetStrategicUnitCollection().At(0) == &unit &&
          iron.GetResourceProjectCollection().At(0) == &project, "borrowed resource references");
    auto& production = strategic.GetUnitProduction();
    production.Initialize(&minor);
    const auto type = GameCore::UnitTypes{9};
    Check(&std::as_const(strategic).GetUnitProduction() == &production && !production.IsUnitOfConcern(type, false),
          "empty production component");
    production.m_offenseUnits.resize(2);
    for (auto& info : production.m_offenseUnits) info.UnitType = type;
    production.m_offenseUnits.front().IsObsolete = true;
    production.m_offenseUnits.back().IsObsolete = false;
    Check(production.IsUnitOfConcern(type, false) && !production.IsUnitOfConcern(type, true) &&
          defs.GainResourceValue(minor, GameCore::ResourceTypes{2}, 1, rate, 0, 100).raw == 0, "first matching unit obsolete");
    production.m_offenseUnits.front().UnitType = GameCore::UnitTypes{8};
    Check(defs.GainResourceValue(minor, GameCore::ResourceTypes{2}, 1, rate, 0, 100).raw == 55 * 256 &&
          defs.GainResourceValue(minor, GameCore::ResourceTypes{2}, -1, rate, 0, 0).raw == -9999 * 256 &&
          defs.GainResourceValue(minor, GameCore::ResourceTypes{2}, 30, rate, 0, 100).raw == 800 * 256,
          "strategic unit maintenance, project premium, invalid loss and cap");
    stock.Stock()[2].amounts[0] = 9;
    Check(defs.GainResourceValue(minor, GameCore::ResourceTypes{2}, 5, rate, 0, 0).raw == 52 * 256 + 128 &&
          defs.GainResourceValue(minor, GameCore::ResourceTypes{2}, 5, rate, 0, 100).raw == 262 * 256 + 128,
          "only immediate gains respect remaining stockpile capacity");
    stock.Stock()[2].amounts[0] = 21;
    Check(defs.GainResourceValue(minor, GameCore::ResourceTypes{2}, -1, rate, 0, 100).raw == -13440 &&
          defs.GainResourceValue(minor, GameCore::ResourceTypes{2}, -2, rate, 0, 100).raw == -40320,
          "strategic loss premium requires crossing below the target");
    stock.Stock()[2].amounts[0] = 40;
    Check(defs.GainResourceValue(minor, GameCore::ResourceTypes{2}, 1, rate, 0, 100).raw == 0,
          "no strategic gain beyond twice the target");
    stock.Stock()[2].amounts[0] = 9;
    Simulation::ResourceClimate climate;
    Simulation::UnitActivation activation{minor.id, climate};
    activation.demand = {0, 0, 27};
    upkeep.unit_activation = &activation;
    stock.ChangeAccumulatedResourcesPerTurn(2, 2);
    Check(defs.GainResourceValue(minor, GameCore::ResourceTypes{2}, 1, rate, 0, 100).raw == 52 * 256,
          "net unit demand raises the target below half a unit cost");
    stock.Stock()[2].amounts[0] = 10;
    Check(defs.GainResourceValue(minor, GameCore::ResourceTypes{2}, 1, rate, 0, 100).raw == 52 * 256 + 128,
          "exactly half the target does not trigger shortage pricing");
    GameCore::Context::Globals::ms_pkCurrentContext = nullptr;
}

struct Fixture {
    Simulation::Map::LiveCityMap map{5, 5, true, false};
    GameCore::AI::ValueManager defs{types};
    GameCore::Map::Improvement::Yields rules{map, defs};
    const GameCore::Map::IInstance::Plot& center = *map.GetPlot(0, 2);
    Plot& plot = rules.plots[center.index];
    GameCore::Game::Techs techs;
    GameCore::Game::Culture culture;
    GameCore::Player::Techs tech_state{techs};
    GameCore::Player::Culture civic_state{culture};
    Player owner;
    GameCore::City::Buildings buildings;

    Fixture() {
        defs.yields = {{food}, {production}, {gold, 0.5f}, {science}, {Simulation::PlotYield::culture}, {faith}};
        defs.terrains = PlotRows::terrains({{111}, {112, true}});
        defs.features = PlotRows::features({{222}, {223, true}, {224, false, true}});
        defs.districts = {{city_center}, {0x1001}, {0x1002}};
        defs.improvements = {{0x2001}, {0x2002}};
        defs.buildings = {{0x3001}, {0x3002}, {0x3003}};
        defs.resources = PlotRows::resources({{0x4001, 0x5001, "bonus"}, {0x4002, artifact_class, "artifact"}});
        techs.definitions.resize(2);
        Simulation::Test::SetResearchNodes(techs, {{0}, {1}});
        culture.definitions.resize(2);
        Simulation::Test::SetResearchNodes(culture, {{0}, {1}});
        tech_state = GameCore::Player::Techs(techs);
        civic_state = GameCore::Player::Culture(culture);
        rules.techs = &techs;
        rules.culture = &culture;
        owner.techs = &tech_state;
        owner.culture = &civic_state;
        owner.unlocked = {false, false};
        owner.terrain_work.resize(2);
        rules.players.slots[0] = {1, &owner};
        buildings.entries.resize(3);
        rules.cities.push_back({{0, 7}, center.index, &buildings});
        plot.owner = 0;
        plot.city_id = 7;
    }

    Index index(Index dir) const { return map.GetAdjacentPlot(center.location, dir)->index; }
    Plot& neighbor(Index dir) { return rules.plots.at(index(dir)); }
};

void CheckResourceIndex() {
    auto resource = PlotRows::resource({123, 456, "bonus"});
    resource.collection_index = 0x80000007u;
    Check(resource.GetCollectionIndex() == 0x80000007u, "resource index preserves high bit");
}

void CheckResourceDefinition() {
    auto resource = PlotRows::resource({0x81234567u, 456, "bonus"});
    Check(resource.GetTypeHash() == 0x81234567u && resource.GetResourceTypeHash() == 0x81234567u,
          "shared unsigned resource hash");
    resource.SetResourceType("RESOURCE_TEST");
    resource.SetResourceClassType("RESOURCECLASS_ARTIFACT");
    resource.SetPeakEra("ERA_TEST");
    Check(resource.GetTypeName() == resource.GetResourceType()
        && resource.GetResourceType() == resource.name.c_str() && resource.name == "RESOURCE_TEST"
        && resource.GetTypeHash() == GameCore::Utilities::MakeHash("RESOURCE_TEST")
        && resource.GetResourceClassType() == resource.class_name.c_str()
        && resource.class_hash == artifact_class && resource.GetPeakEra() == resource.peak_era.c_str()
        && resource.peak_era == "ERA_TEST", "resource strings and hashes");
    resource.SetResourceType("");
    Check(resource.GetResourceTypeHash() == 0xffffffffu, "empty string still hashed");
    resource.SetResourceType(nullptr);
    resource.SetResourceClassType(nullptr);
    resource.SetPeakEra(nullptr);
    Check(!resource.GetTypeHash() && !resource.class_hash && !*resource.GetResourceType()
        && !*resource.GetResourceClassType() && !*resource.GetPeakEra(), "null clears strings and hashes");

    resource.SetHappiness(low);
    resource.SetSeaFrequency(limit);
    resource.SetFrequency(-8);
    Check(resource.GetFrequency() == -8 && resource.GetSeaFrequency() == limit
        && resource.GetHappiness() == low, "independent signed resource properties");
    Check(!resource.GetPrereqCivic() && !resource.GetPrereqTech()
        && !resource.GetPrereqCivicReference() && !resource.GetPrereqTechReference(),
          "absent prerequisite names and references");
    resource.SetPrereqTech("TECH_TEST");
    resource.SetPrereqCivic("");
    Check(resource.GetPrereqTech() == resource.prereq_tech->c_str()
        && *resource.prereq_tech == "TECH_TEST" && resource.GetPrereqCivic()
        && !*resource.GetPrereqCivic(), "empty civic remains present");
    resource.SetPrereqTech("");
    resource.SetPrereqCivic("CIVIC_TEST");
    Check(resource.GetPrereqCivic() == resource.prereq_civic->c_str()
        && *resource.prereq_civic == "CIVIC_TEST" && resource.GetPrereqTech()
        && !*resource.GetPrereqTech(), "empty technology remains present");
    const GameCore::Definition::Technology tech{11};
    const GameCore::Definition::Civic civic{12};
    resource.SetPrereqTechReference(&tech);
    resource.SetPrereqCivicReference(&civic);
    resource.SetPrereqTech(nullptr);
    resource.SetPrereqCivic(nullptr);
    Check(!resource.GetPrereqTech() && !resource.GetPrereqCivic()
        && resource.GetPrereqTechReference() == &tech && resource.GetPrereqCivicReference() == &civic,
          "clearing optional names preserves resolved pointers");
    resource.SetPrereqTechReference(nullptr);
    resource.SetPrereqCivicReference(nullptr);
    Check(!resource.GetPrereqTechReference() && !resource.GetPrereqCivicReference(),
          "clearing resolved prerequisites");

    GameCore::Definition::Resource_Harvest harvest;
    GameCore::Definition::Improvement_ValidResource improvement;
    const auto& harvests = resource.GetHarvests();
    const auto& valid = resource.GetImprovementCollection();
    resource.harvests.m_Items = {nullptr, &harvest, &harvest};
    resource.improvements.m_Items = {&improvement, nullptr};
    resource.valid_terrains = {2, 1, 2};
    resource.changes = {std::nullopt, Change{1, 5}};
    Check(&harvests == &resource.harvests && harvests.At(2) == &harvest
        && &valid == &resource.improvements && valid.At(0) == &improvement
        && &resource.GetValidTerrains() == &resource.valid_terrain_refs
        && &resource.GetYieldChangeCollection() == &resource.yield_change_collection, "ordered reference collections");
}

void CheckPlotYieldData() {
    GameEffects::PlotYieldData data{nullptr, nullptr, GameCore::ImprovementTypes(-1)};
    Check(!data.GetPlot() && !data.GetCity() && data.GetPlotIndex() == -1
        && data.GetPlotLocation() == Simulation::PlotCoord::Default() && data.GetPlotYields().empty(),
          "unbound plot sentinels");
    const auto type = GameCore::YieldTypes(3);
    data.m_PlotYields = {{type, low}, {type, limit}};
    auto copy = data.GetPlotYields();
    Check(copy.size() == 2 && std::get<1>(copy[0]) == low && std::get<1>(copy[1]) == limit,
          "yield copy retains duplicate order");
    std::get<1>(copy.front()) = 1;
    data.ChangePlotYield(type, 1);
    Check(data.GetPlotYield(type) == low + 1 && std::get<1>(data.GetPlotYields().back()) == limit,
          "first match changes independently of copied rows");
}

void CheckYieldContributions() {
    using Contribution = GameCore::Map::Improvement::Yields::YieldContributions;
    Contribution source;
    Check(source.kPlots.empty() && source.kPlots.capacity() == 0, "empty contribution plot storage");
    source.uiAdjacencyYieldChangeType = 0xf0000001u;
    source.kPlots.reserve(16);
    source.kPlots = {3, -1, 3, 7};
    const auto* data = source.kPlots.data();
    const auto capacity = source.kPlots.capacity();
    {
        Contribution target(std::move(source));
        Check(target.uiAdjacencyYieldChangeType == 0xf0000001u &&
              target.kPlots == std::vector<int>{3, -1, 3, 7} && target.kPlots.data() == data &&
              target.kPlots.capacity() == capacity, "move preserves type, order, allocation and spare capacity");
        Check(source.uiAdjacencyYieldChangeType == target.uiAdjacencyYieldChangeType &&
              source.kPlots.empty() && source.kPlots.capacity() == 0, "only plot storage transferred");
    }
    source.kPlots.push_back(8);
    Check(source.kPlots.front() == 8, "moved source remains usable after target destruction");
}

void CheckBoundDefinitions() {
    Fixture f;
    GameCore::Definition::Terrain_YieldChange terrain;
    GameCore::Definition::Feature_YieldChange feature;
    GameCore::Definition::Resource_YieldChange resource;
    GameCore::Definition::Feature_AdjacentYield adjacent;
    GameCore::Definition::Yield yield;
    terrain.m_TerrainTypeHash = 111;
    feature.m_FeatureTypeHash = 222;
    feature.m_YieldTypeHash = terrain.m_YieldTypeHash = production;
    terrain.m_YieldChange = 2;
    feature.m_YieldChange = -1;
    resource.m_YieldChange = 4;
    adjacent.m_YieldChange = 3;
    yield.m_CollectionIndex = 1;
    f.defs.terrain_changes = {terrain, {111, {production, 50}}};
    f.defs.feature_changes = {feature};
    auto& type = f.defs.resources[0];
    GameCore::Definition::Resource_YieldChangeReferenceCollection changes;
    changes.push_back(nullptr);
    changes.push_back(&resource);
    type.SetYieldChangeCollection(std::move(changes));
    GameCore::Definition::Feature_AdjacentYieldReferenceCollection nearby;
    nearby.push_back(&adjacent);
    nearby.push_back(&adjacent);
    f.defs.features[2].SetAdjacentYields(std::move(nearby));
    f.plot.terrain = f.plot.feature = f.plot.resource = 0;
    f.neighbor(0).feature = 2;
    const auto result = [&] { return f.rules.GetPlotYield(f.center, 1, 0, false); };
    Check(result() == 3, "terrain doubled then feature subtracted, null yield references skipped");
    resource.m_YieldReference = adjacent.m_YieldReference = &yield;
    Check(result() == 13, "resource and duplicate adjacent references use collection index");
    f.techs.definitions[1].collection_index = f.culture.definitions[1].collection_index = 1;
    type.SetPrereqTechReference(&f.techs.definitions[1]);
    type.SetPrereqCivicReference(&f.culture.definitions[1]);
    Check(result() == 9, "locked resource suppressed");
    f.tech_state.acquired[1] = true;
    Check(result() == 9, "civic required after technology");
    f.civic_state.acquired[1] = true;
    Check(result() == 13, "both resolved prerequisites acquired");
    f.defs.features[2].SetIsDoubleAdjacentTerrainYield(false);
    terrain.m_YieldChange = 7;
    Check(result() == 16, "live terrain and feature flags");
    f.defs.features[0].SetIsNaturalWonder(true);
    feature.m_YieldChange = 8;
    Check(result() == 18, "natural wonder replaces terrain before resource and adjacent changes");
    yield.m_CollectionIndex = 0;
    Check(result() == 8, "changed reference index takes effect without rebuilding collections");
}

void CheckTerrainDefinition() {
    GameCore::Definition::Terrain terrain;
    terrain.hash = 0xf1234567u;
    terrain.collection_index = 0x80000002u;
    terrain.name = "TERRAIN_TEST";
    Check(terrain.GetCollectionIndex() == 0x80000002u && terrain.GetTypeHash() == 0xf1234567u
        && terrain.GetTerrainTypeHash() == 0xf1234567u, "terrain index and shared type hash");
    Check(terrain.GetTypeName() == terrain.name.c_str()
        && terrain.GetTypeName() == terrain.GetTerrainType(), "terrain type string storage");
    terrain.SetTerrainType("TERRAIN_NEW");
    Check(terrain.name == "TERRAIN_NEW" && terrain.hash == GameCore::Utilities::MakeHash("TERRAIN_NEW"),
          "terrain type updates hash");
    terrain.SetTerrainType(nullptr);
    Check(terrain.name.empty() && !terrain.hash, "null clears terrain type");
    terrain.water = true;
    terrain.SetIsMountain(true);
    Check(terrain.IsMountain() && terrain.IsWater(), "independent mountain flag");
    terrain.SetIsMountain(false);
    Check(!terrain.IsMountain() && terrain.IsWater(), "clearing mountain preserves water");
    terrain.antiquity_priority = low;
    terrain.defense_modifier = limit;
    Check(terrain.GetAntiquityPriority() == low && terrain.GetDefenseModifier() == limit,
          "signed terrain properties");
    terrain.hills = true;
    for (unsigned mask = 0; mask < 8; ++mask) {
        terrain.impassable = mask & 1;
        terrain.shallow_water = mask & 2;
        terrain.water = mask & 4;
        Check(terrain.IsImpassable() == terrain.impassable
            && terrain.IsShallowWater() == terrain.shallow_water
            && terrain.IsWater() == terrain.water, "independent terrain flags");
    }
    const auto& classes = terrain.GetTerrainClasses();
    GameCore::Definition::TerrainClass target;
    target.SetCollectionIndex(2);
    GameCore::Definition::TerrainClassReferenceCollection refs;
    refs.push_back(&target);
    terrain.SetTerrainClasses(std::move(refs));
    Check(&classes == &terrain.terrain_classes && classes.At(0) == &target, "terrain class collection identity");
}

void CheckFeatureDefinition() {
    GameCore::Definition::Feature feature;
    feature.hash = 0x80000003u;
    feature.collection_index = 0xffffffffu;
    feature.name = "FEATURE_TEST";
    Check(feature.GetCollectionIndex() == 0xffffffffu && feature.GetTypeHash() == 0x80000003u
        && feature.GetFeatureTypeHash() == 0x80000003u, "feature index and shared type hash");
    Check(feature.GetTypeName() == feature.name.c_str()
        && feature.GetTypeName() == feature.GetFeatureType(), "feature type string storage");
    feature.SetFeatureType("FEATURE_NEW");
    Check(feature.name == "FEATURE_NEW" && feature.hash == GameCore::Utilities::MakeHash("FEATURE_NEW"),
          "feature type updates hash");
    feature.SetFeatureType(nullptr);
    Check(feature.name.empty() && !feature.hash, "null clears feature type");
    feature.SetIsNaturalWonder(true);
    feature.SetIsDoubleAdjacentTerrainYield(true);
    Check(feature.IsNaturalWonder() && feature.IsDoubleAdjacentTerrainYield(), "distinct yield flags");
    feature.SetIsNaturalWonder(false);
    feature.SetIsDoubleAdjacentTerrainYield(false);
    Check(!feature.IsNaturalWonder() && !feature.IsDoubleAdjacentTerrainYield(), "clear both flags");
    GameCore::Definition::Feature_YieldChange row;
    feature.yield_changes.m_Items = {nullptr, &row};
    Check(&feature.GetYieldChanges() == &feature.yield_changes && feature.GetYieldChanges().At(1) == &row,
          "feature-specific yield rows");
    Check(feature.GetCustomPlacement() == nullptr, "absent placement");
    feature.custom_placement = "";
    Check(feature.GetCustomPlacement() && *feature.GetCustomPlacement() == 0, "empty placement");
    feature.custom_placement = "TestPlacement";
    Check(feature.GetCustomPlacement() == feature.custom_placement->c_str(), "placement storage");

    feature.antiquity_priority = limit;
    feature.danger_value = low;
    feature.defense_modifier = -9;
    feature.movement_change = -2;
    Check(feature.GetAntiquityPriority() == limit && feature.GetDangerValue() == low
        && feature.GetDefenseModifier() == -9 && feature.GetMovementChange() == -2,
          "signed feature properties");
    feature.max_distance_land = 18;
    feature.min_distance_land = -1;
    feature.min_distance_wonder = 5;
    feature.tiles = 3;
    Check(feature.GetMaxDistanceLand() == 18 && feature.GetMinDistanceLand() == -1
        && feature.GetMinDistanceNW() == 5 && feature.GetTiles() == 3, "feature placement limits");

    const std::array flags{&feature.coast, &feature.double_adjacent_terrain,
        &feature.follow_rules_in_wb, &feature.impassable, &feature.lake, &feature.natural_wonder,
        &feature.no_adjacent_features, &feature.no_coast, &feature.no_river, &feature.removable,
        &feature.requires_river, &feature.settlement};
    for (auto* flag : flags) {
        *flag = true;
        const std::array observed{feature.IsCoast(), feature.IsDoubleAdjacentTerrainYield(),
            feature.IsFollowRulesInWB(), feature.IsImpassable(), feature.IsLake(),
            feature.IsNaturalWonder(), feature.IsNoAdjacentFeatures(), feature.IsNoCoast(),
            feature.IsNoRiver(), feature.IsRemovable(), feature.IsRequiresRiver(),
            feature.IsSettlement()};
        for (std::size_t i = 0; i < flags.size(); ++i) {
            Check(observed[i] == *flags[i], "independent feature flags");
        }
        *flag = false;
    }

    Check(&feature.GetAdjacentFeatures() == &feature.adjacent_feature_refs
        && &feature.GetAdjacentTerrains() == &feature.adjacent_terrain_refs
        && &feature.GetNotAdjacentTerrains() == &feature.not_adjacent_terrain_refs
        && &feature.GetNotNearFeatures() == &feature.not_near_feature_refs
        && &feature.GetValidTerrains() == &feature.valid_terrain_refs, "feature placement collections");
    feature.adjacent = {{-1, 0}, {3, -4}};
    GameCore::Definition::Feature_Remove removal;
    removal.SetYield(19);
    feature.removal_yields.push_back(&removal);
    Check(&feature.GetAdjacentYields() == &feature.adjacent_yields
        && &feature.GetFeatureRemoveCollection() == &feature.removal_yields,
          "feature yield collections");
    Check(!feature.GetRemoveTechReference(), "absent removal technology");
    const GameCore::Definition::Technology technology{17};
    feature.remove_tech = &technology;
    Check(feature.GetRemoveTechReference() == &technology, "resolved removal technology");
}

void CheckNamesAndPlayers() {
    const YieldTypes permuted{4, 1, 5, 0, 3, 2};
    Check(permuted.NameToYieldType(food) == 4 && permuted.NameToYieldType(production) == 1
        && permuted.NameToYieldType(gold) == 5 && permuted.NameToYieldType(science) == 0
        && permuted.NameToYieldType(culture) == 3 && permuted.NameToYieldType(faith) == 2
        && permuted.NameToYieldType(2) == -1, "six globals by hash");
    Fixture f;
    auto& p = f.rules.players;
    Check(!p.IsValidRange(-1) && p.IsValidRange(64) && !p.IsValidRange(65), "slot bounds");
    p.slots[64] = {2, nullptr};
    Check(p.IsValid(64) && !p.IsValid(1) && !p.IsValid(65), "player mapping");
    Check(p.GetValidPlayer(0) == &f.owner && !p.GetValidPlayer(64) && !p.GetValidPlayer(-1),
          "valid slot with null player");
    f.owner.terrain_work = {-1, 2};
    Check(!f.owner.GetTerrainWorkImpassable(0) && f.owner.GetTerrainWorkImpassable(1),
          "positive terrain work counts");
    Check(f.owner.GetRevealedResourceType(0) == -1, "missing resource layer");
    f.owner.revealed = {0xffff, 0x8000, 99};
    Check(f.owner.GetRevealedResourceType(1) == -32768 && f.owner.GetRevealedResourceType(2) == 99
        && f.owner.GetRevealedResourceType(-1) == 0, "short resource layer");
}

void CheckCachedPlot() {
    Fixture f;
    Check(Plot::IsFinalKindOf(0) && !Plot::IsFinalKindOf(0x49ec56a8)
        && !GameCore::Cache::Map::Plot::Instance::IsFinalKindOf(0) && GameCore::Cache::Map::Plot::Instance::IsFinalKindOf(0x49ec56a8),
        "live and cached final kinds");
    // A cached plot's index has no bearing on the live map. Resolve its location
    // through the horizontal seam, including for the owner and the appeal callback.
    GameCore::Cache::Map::Plot::Instance cached{{f.index(0), {5, 2}}};
    f.neighbor(0).wonder = 0;
    f.plot.improvement = 0;
    f.defs.improvements[0].appeal_yield = food;
    f.defs.improvements[0].appeal_percent = 100;
    f.plot.appeal = 3;
    f.rules.features.changes[f.center.index] = {7};
    Check(f.rules.GetYield(cached, 0, 63) == 10 && f.rules.GetYield(cached, 0, -1, true) == 7,
        "cached query resolves owner and feature storage at live coordinates");
    f.plot.owner = -1;
    f.rules.unowned_appeal = [&](const GameCore::Map::IInstance::Plot& plot) {
        Check(&plot == &f.center, "canonical map plot passed to appeal");
        return 4;
    };
    Check(f.rules.GetYield(cached, 0, -1) == 11, "cached plot uses live map after owner change");
    cached.plot.location = {0, -1};
    bool rejected = false;
    try {
        (void)f.rules.GetYield(cached, 0, -1);
    } catch (const std::invalid_argument&) {
        rejected = true;
    }
    Check(rejected, "missing live plot is an invalid query input");
}

void CheckProperties() {
    Fixture f;
    for (std::uint16_t tag = 0; tag <= 23; ++tag) {
        Property value{tag, 0x12345678fffffffeULL};
        const bool accepted = tag == 1 || tag == 2 || tag == 3 || tag == 5 || tag == 20 || tag == 21;
        Check(value.AsInt() == (accepted ? -2 : 0)
            && value.AsUnsigned() == (accepted ? 0xfffffffeu : 0u), "scalar conversion uses low word");
        value.flags = 0x20000000;
        Check(value.AsInt() == 0 && value.AsUnsigned() == 0, "array conversions return zero");
    }
    auto& plot = f.plot;
    plot.improvement = 1;
    Check(plot.GetDynamicProperties().empty() && plot.GetDynamicProperties(99).empty()
        && plot.GetDynamicProperties(improvement_properties).empty() && !plot.properties, "empty lookup has no allocation");
    auto root = std::make_shared<PropertyMap>();
    plot.properties = root;
    auto improvement = std::make_shared<PropertyMap>();
    auto values = std::make_shared<PropertyMap>();
    const auto result = [&] { return f.rules.GetYield(f.center, 2, -1); };
    Check(&plot.GetDynamicProperties(root_properties) == root.get()
        && result() == 0 && root->empty(), "root key and missing improvement");
    auto& outer = (*root)[improvement_properties];
    outer = {5, 0, 0, improvement};
    Check(plot.GetDynamicProperties(improvement_properties).empty() && &plot.GetDynamicProperties(improvement_properties) != improvement.get(),
        "noncontainer improvement tag");
    outer.type = 10;
    Check(&plot.GetDynamicProperties(improvement_properties) == improvement.get() && result() == 0 && improvement->empty(),
        "empty improvement stays empty");
    auto& changes = (*improvement)[yield_changes];
    changes.type = 10;
    Check(!changes.AsMap() && result() == 0, "null map payload");
    changes.entries = values;
    Check(changes.AsMap() == values.get() && result() == 0 && values->empty(),
        "missing yield lookup does not insert");
    (*values)[2] = {2, 99};
    (*values)[gold] = {21, 0x100000003ULL};
    Check(result() == 3 && f.rules.GetYield(f.center, 2, -1, true) == 0,
        "lookup by hash independent of declared rows and skipped for natural queries");
    outer.type = 22;
    Check(result() == 3, "alternate outer keyed container");
    changes.type = 22;
    Check(!changes.AsMap() && result() == 0, "inner container must be a map");
    changes.type = 10;
    (*values)[gold].flags = 0x20000000;
    Check(result() == 0, "array yield entry");
    (*values)[gold] = {2, 0xffffffffu};
    f.rules.features.changes[f.center.index] = {0, 0, low};
    Check(result() == limit, "signed property addition wraps");
    plot.pillaged = true;
    Check(plot.IsImprovementPillaged() && result() == low, "pillage suppresses property lookup");
}

void CheckVisibility() {
    Fixture f;
    auto& r = f.rules;
    auto& resource = f.defs.resources[0];
    resource.tech = resource.civic = 0;
    resource.changes = {std::nullopt, Change{-1, 99}, Change{1, 5}, Change{1, 88}};
    f.plot.resource = 0;
    Check(!r.IsResourceVisible(f.owner, -1) && !r.IsResourceVisible(f.owner, 999)
        && !r.IsResourceVisible(f.owner, 0), "unresolved and locked resources");
    f.tech_state.acquired[0] = true;
    Check(r.GetPlayerVisibleResource(f.owner, 0) == -1, "civic still required");
    f.civic_state.acquired[0] = true;
    Check(r.GetVisibleResource(f.owner, 0x4001) == 0x4001, "hash input kept");
    f.defs.conditions = {std::nullopt, Condition{0x4002, true}, Condition{0x4001, false}};
    Check(r.GetVisibleResource(0, 0) == 0, "both prerequisites met");
    f.defs.conditions.push_back(Condition{0x4001, true});
    Check(!r.IsResourceVisible(f.owner, 0) && r.GetVisibleResource(-1, 0) == 0
        && r.GetVisibleResource(1000, 0) == 0, "effect lock and observer bypass");
    Check(r.GetPlotYield(f.center, 1, 1000, true) == 0, "political owner overrides fallback");
    f.plot.owner = -1;
    r.local_observer = 0;
    Check(r.GetPlotYield(f.center, 1) == 0 && r.GetYield(f.center, 1, -1, true) == 5,
          "local observer and first resource row");
    Player suzerain;
    suzerain.unlocked = {true, false};
    r.players.slots[1] = {0, &suzerain};
    f.owner.suzerain = 1;
    Check(r.IsResourceVisible(f.owner, 0) && r.GetPlotYield(f.center, 1) == 5,
          "suzerain grant precedes condition");
}

void CheckBase() {
    Fixture f;
    auto& r = f.rules;
    auto& p = f.plot;
    Check(!p.IsWater(f.defs) && !p.IsNaturalWonder(f.defs), "missing definitions");
    for (auto i : {1, 15, 16}) {
        p.terrain = i;
        Check(p.IsWater(f.defs), "water shortcuts and definition");
    }
    p.terrain = 0;
    p.impassable = true;
    f.defs.terrain_changes = {{111, {food, 2}}, {111, {food, 9}}, {111, {faith, limit}}};
    Check(r.GetYield(f.center, 0, -1) == 0, "owner cannot work impassable");
    Simulation::Test::PlayerAmountFixture subject;
    auto& live = subject.game.players[0];
    live.terrain_work_impassable.resize(2);
    f.owner.terrain_work_source = &live.terrain_work_impassable;
    auto mountain = std::make_unique<GameCore::Definition::Terrain>();
    mountain->SetTerrainType("TERRAIN_MOUNTAIN");
    mountain->SetCollectionIndex(0);
    const_cast<GameCore::Definition::TerrainCollection&>(GameCore::Definitions::GetTerrainDefinitions()).push_back(std::move(mountain));
    subject.definition->arguments = {{"TerrainType", "TERRAIN_MOUNTAIN"}, {"Ignore", "true"}};
    auto grant = GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTerrainWorkImpassableModifier>{}.Create(subject.params);
    Check(grant && grant->Apply(subject.recipient, 1) && r.GetYield(f.center, 0, -1) == 2,
          "live modifier grants access");
    Check(grant->Remove(subject.recipient, 1) && r.GetYield(f.center, 0, -1) == 0,
          "removing modifier restores impassability");
    f.owner.terrain_work_source = nullptr;
    f.owner.terrain_work[0] = 1;
    Check(r.GetYield(f.center, 0, -1) == 2, "impassable allowed");
    p.owner = -1;
    Check(r.GetYield(f.center, 0, 0) == 0, "fallback cannot work impassable");
    p.impassable = false;
    p.wonder = 0;
    Check(r.GetYield(f.center, 0, 0) == 0, "even an unfinished wonder blocks");
    p.wonder = -1;
    f.neighbor(0).feature = f.neighbor(5).feature = 2;
    f.defs.features[2].adjacent = {{-1, 90}, {0, 1}, {0, 2}, {3, 3}};
    Check(r.GetYield(f.center, 0, -1, true) == 10 && r.GetYield(f.center, 5, -1) == -2,
          "single doubling across seam, every adjacent row and wrapping product");
    f.defs.feature_changes = {{222, {food, -3}}, {222, {food, 12}}, {223, {food, 1}}};
    p.feature = 0;
    Check(r.GetYield(f.center, 0, -1) == 7, "first matching feature row");
    p.feature = 1;
    Check(p.IsNaturalWonder(f.defs) && r.GetYield(f.center, 0, -1) == 7,
          "natural wonder clears terrain");
    r.features.fallback = {8, 2};
    r.features.changes[f.center.index] = {4};
    Check(r.features.GetPlotYield(-1, 1) == 2 && r.features.GetPlotYield(f.center.index, 1) == 0
        && r.features.GetPlotYield(f.center.index, -1) == 0, "sparse and index defaults");
    Check(r.GetYield(f.center, 0, -1) == 11, "stored feature yield");
    p.feature = -1;
    p.terrain = -1;
    Check(r.GetYield(f.center, 0, -1) == 10, "stored change without a current feature");
    DistrictState center{0};
    p.district = &center;
    GameEffects::PlotYieldData effects{nullptr, nullptr, GameCore::ImprovementTypes(-1)};
    effects.m_PlotYields = {{GameCore::YieldTypes(0), -3}, {GameCore::YieldTypes(0), 6}, {GameCore::YieldTypes(1), 5}};
    Check(effects.GetPlotYield(GameCore::YieldTypes(0)) == -3 && effects.GetPlotYield(GameCore::YieldTypes(4)) == 0, "first effect entry");
    p.effects = &effects;
    r.features.changes[f.center.index] = {-8};
    Check(p.IsCity(f.defs) && r.GetYield(f.center, 0, -1) == 5
        && r.GetYield(f.center, 1, -1) == 6 && r.GetYield(f.center, 0, -1, true) == -2,
          "center minima precede effects and neighbors");
}

void CheckDistricts() {
    Fixture f;
    auto& p = f.plot;
    auto& r = f.rules;
    Check(p.GetDistrictType() == -1 && !p.IsDistrictComplete() && !p.IsDistrictPillaged()
        && !p.IsCity(f.defs), "missing district");
    DistrictState district{1, false, true};
    p.district = &district;
    f.defs.districts[1].citizens = {std::nullopt, NamedChange{food, 1}, NamedChange{food, 3}};
    f.defs.buildings[0].citizens = {NamedChange{food, 4}, NamedChange{science, 3}};
    f.defs.buildings[1].citizens = {NamedChange{food, 20}};
    f.defs.buildings[2].citizens = {std::nullopt, NamedChange{food, -1}, NamedChange{food, 1}};
    f.buildings.SetBuildingLocation(0, f.center.index);
    f.buildings.SetBuildingLocation(1, f.index(1));
    f.buildings.SetBuildingLocation(2, f.center.index);
    f.buildings.entries[0].pillaged = true;
    std::vector<Index> found{123};
    Check(r.GetBuildingsAtLocation(f.buildings, f.center.index, found) == 2
        && found == std::vector<Index>{0, 2}, "location lookup clears output in definition order");
    Check(p.GetDistrictType() == 1 && p.IsDistrictPillaged() && r.GetYield(f.center, 0, 0) == 0,
          "unfinished district");
    district.complete = true;
    r.climate.droughts = {Drought{0, true, {f.center.index}}};
    Check(p.IsDistrictComplete() && r.GetYield(f.center, 0, 0) == 8
        && r.GetYield(f.center, 3, 0) == 3 && r.GetYield(f.center, 0, 0, true) == 0,
          "district and pillaged building citizen rows bypass drought");
    p.city_id = 8;
    Check(r.GetYield(f.center, 0, 0) == 4, "unresolved city skips buildings");
    p.district = nullptr;
    p.appeal = 3;
    auto& adjacent = f.neighbor(1);
    adjacent.district = &district;
    adjacent.owner = 0;
    adjacent.city_id = 7;
    f.defs.districts[1].adjacent = {{{4, 2}, 3, 7, 0x3002, true}, {{4, 4}, -2, 3, 0xffff, false},
        {{4, 8}, 4, 9, 0xffff, false}, {{4, 16}, 3, 3, 0x3003, false}};
    Check(r.GetYield(f.center, 4, 0) == 6 && r.GetYield(f.center, 4, 0, true) == 0,
          "inclusive appeal bounds, unknown and misplaced buildings");
    f.buildings.entries[1].pillaged = true;
    Check(r.GetYield(f.center, 4, 0) == 4, "adjacent building pillage matters");
    f.buildings.entries[1].pillaged = false;
    p.improvement = 0;
    p.pillaged = true;
    Check(r.GetYield(f.center, 4, 0) == 4, "pillaged improvement still blocks unimproved rule");
    p.owner = -1;
    Check(r.GetYield(f.center, 4, 0) == 0, "same-owner guard before unowned appeal");
}

void CheckDrought() {
    Fixture f;
    auto& r = f.rules;
    auto& city = r.cities[0];
    r.climate.droughts = {std::nullopt, Drought{1, false, {f.center.index}},
        Drought{2, true, {f.center.index}}, Drought{3, true, {f.center.index}}};
    Check(r.climate.GetActiveDroughtTypeAtPlot(f.center.index) == 2
        && r.climate.GetActiveDroughtTypeAtPlot(7) == -1, "first active drought");
    r.features.fallback = {low, -1};
    Check(r.GetYield(f.center, 0, 0, true) == limit && r.GetYield(f.center, 1, 0) == -1,
          "even natural food wraps before the drought clamp");
    r.features.fallback = {-3};
    Check(r.GetYield(f.center, 0, 0) == 0, "drought clamps negative");
    r.features.fallback = {3};
    f.defs.districts[1].replaced_by = {-1, 2};
    Check(f.defs.AreSameOrReplacement(2, 1) && f.defs.AreSameOrReplacement(1, 2)
        && f.defs.AreSameOrReplacement(0, 0) && !f.defs.AreSameOrReplacement(1, -1),
          "symmetric direct replacements");
    DistrictState dam{2, false, true};
    city.districts = {nullptr, &dam};
    Check(!city.HasDistrict(f.defs, 2, false, true), "missing instance terminates district lookup");
    city.districts = {&dam};
    Check(city.HasDistrict(f.defs, 0x1001, false, true) && !city.HasDistrict(f.defs, 1, false, false)
        && !city.HasDistrict(f.defs, 1, true, true), "district completion and replacement flags");
    f.defs.district_xp2 = {{0x1001, true}};
    Check(!r.HasDroughtPrevention(city) && r.GetYield(f.center, 0, 0) == 2, "incomplete dam");
    dam.complete = true;
    Check(r.HasDroughtPrevention(city) && r.GetYield(f.center, 0, 0, true) == 3,
          "completed pillaged replacement district prevents drought");
    city.districts.clear();
    f.defs.improvement_xp2 = {{0x2001, true}};
    city.plots = {-1, f.index(1)};
    auto& neighbor = f.neighbor(1);
    neighbor.improvement = 0;
    neighbor.city_id = 7;
    neighbor.owner = 0;
    neighbor.pillaged = true;
    Check(!r.HasDroughtPrevention(city), "pillaged improvement");
    neighbor.pillaged = false;
    Check(r.HasDroughtPrevention(city), "present city improvement");
    neighbor.owner = 1;
    Check(!r.HasDroughtPrevention(city), "owning city must resolve");
    r.cities.push_back({{1, 7}});
    Check(r.HasDroughtPrevention(r.cities[0]), "native city ID comparison omits owner");
}

void CheckLateBonuses() {
    Fixture f;
    auto& r = f.rules;
    f.plot.resource = 0;
    f.defs.conditions = {Condition{0x4001, true}};
    f.defs.great_person_classes = {0, 1};
    f.owner.resource_modifiers = {{3, 0, 0, 3}, {3, 0, 0, -1}, {3, 0, 1, 8}, {3, 1, 0, -2}};
    GreatPeople people{{{0, 0}, {1, 0}, {0, 1}, {0, 0}}};
    Check(people.CountPeopleReceivedByPlayer(0, 0) == 2 && people.CountPeopleReceivedByPlayer(-1, 0) == 3,
          "timeline by class and player");
    Check(f.owner.GetYieldChangePerEarnedGreatPersonClassOnResource(3, 0, 0) == 2
        && r.CalculateYieldChangePerEarnedGreatPersonClassOnResource(0, 3, 0) == 0,
          "summed class modifiers without a game");
    r.great_people = &people;
    Check(r.CalculateYieldChangePerEarnedGreatPersonClassOnResource(0, 3, 0) == 4
        && r.GetYield(f.center, 3, -1) == 4, "positive classes on raw, hidden resource");
    GameCore::Map::River::Instance river{2, {}, {{1, 1, 1}, {4, 1, 0}, {9, 1, 1}}};
    f.plot.floodplain_river = &river;
    Check(river.GetFloods(-2) == 3 && river.GetFloods(1) == 2 && river.GetFloods(8) == 0,
          "negative severity selects all floods");
    f.plot.terrain = 0;
    f.plot.improvement = 0;
    f.neighbor(2).terrain = 1;
    f.neighbor(2).owner = 0;
    f.neighbor(2).improvement = 1;
    f.neighbor(2).pillaged = true;
    f.neighbor(1).improvement = 1;
    f.defs.terrain_class_count = 4;
    GameCore::Definition::TerrainClass first, shared;
    GameCore::Definition::TerrainClassReferenceCollection links;
    links.push_back(&first);
    links.push_back(&first);
    links.push_back(&shared);
    GameCore::Definition::TerrainTerrainClassesPropertyBuilder::AssignProperty(&f.defs.terrains[0], std::move(links));
    first.SetCollectionIndex(0);
    shared.SetCollectionIndex(2);
    f.defs.terrains[1].classes = {1, 2};
    r.cities.push_back({{0, 8}, f.index(2)});
    r.cities.push_back({{0, 9}, -1});
    Check(r.GetNumDifferentTerrainTypesForCities(0) == 3
        && r.GetNumDifferentTerrainTypesForCities(1) == 0, "distinct terrain classes across centers");
    shared.SetCollectionIndex(3);
    Check(r.GetNumDifferentTerrainTypesForCities(0) == 4, "late class index is visible through both terrain catalogs");
    shared.SetCollectionIndex(2);
    auto& city = r.cities[0];
    city.per_flood = {0, 0, 0, 2};
    city.terrain_modifiers = {{0, 1, {3, 1}}, {0, 1, {3, -4}}, {0, 0, {3, 17}}, {0, 1, {2, 9}}};
    city.class_modifiers = {{0, {3, 1}}, {0, {3, 2}}, {1, {3, 11}}};
    Check(city.GetYieldPerFlood(3) == 2 && city.GetYieldPerFlood(8) == 0, "per flood index list");
    Check(city.HasCityTerrainAdjacentImprovementModifier(0, 3)
        && !city.HasCityTerrainAdjacentImprovementModifier(1, 3)
        && city.GetCityTerrainAdjacentImprovementModifier(0, 1, 3) == -768,
          "terrain precheck and matching Q8 rows");
    Check(city.GetYieldPerTerrainClassCitiesImprovement(3, 0) == 3
        && city.GetYieldPerTerrainClassCitiesImprovement(4, 0) == 0, "whole class modifiers");
    Check(r.GetYield(f.center, 3, 1000) == 16 && r.GetYield(f.center, 3, 0, true) == 0,
          "4 people + 6 flood - 3 pillaged same-owner neighbor + 9 terrain classes");
    city.per_flood[3] = limit;
    city.class_modifiers = {{0, {3, limit}}};
    Check(r.GetYield(f.center, 3, 0) == -5, "wrapping flood and class products");
}

void CheckBonuses() {
    Fixture f;
    auto& r = f.rules;
    auto& d = f.defs;
    Check(d.NormalizeYields(-257, 2) == -129 && d.NormalizeYields(256, -1) == 0
        && d.NormalizeYields(256, 1, 12 * 256) == 2560
        && d.NormalizeYields(256, 1, -128) == 128, "normalization and upper bonus cap");
    d.yields[3].default_value = -0.1f;
    Check(d.NormalizeYields(256, 3) == -26, "negative fractional weight");
    d.improvements[1].hash = d.improvements[0].hash;
    d.improvements[0].bonuses = {Bonus{{0, 100}, 0, 0}};
    d.improvements[1].bonuses = {std::nullopt, Bonus{{-1, 10}, 0, 0}, Bonus{{1, 20}, 0, 0},
        Bonus{{0, 3}, 0, 0}, Bonus{{0, 4}, 0}, Bonus{{0, -1}, -1, 0}, Bonus{{0, 11}, 1, 1}};
    f.tech_state.acquired[0] = f.civic_state.acquired[0] = true;
    Check(r.GetPlayerBonusTechYieldFrom(0, 0x2001, 0) == 7 * 256
        && r.GetPlayerBonusTechYieldFrom(0, 0, 0) == 100 * 256
        && r.GetPlayerBonusTechYieldFrom(-1, 0, 0) == 0, "tech duplicate hash and direct index");
    Check(r.GetPlayerBonusCivicYieldFrom(0, 0x2001, 0) == 2 * 256
        && r.GetPlayerBonusCivicYieldFrom(0, 123, 0) == 0
        && r.GetPlayerBonusCivicYieldFrom(1, 1, 0) == 0, "civic rows and missing player");
    auto& type = d.improvements[1];
    type.changes = {{0, 2}, {0, 5}, {2, 3}};
    Check(r.GetPlayerYieldFrom(0, 0x2001, 0, &f.center) == 0
        && r.GetPlayerYieldFrom(0, 1, 0, &f.center) == 11
        && r.GetPlayerYieldFrom(0, 1, -1, &f.center) == 8
        && r.GetPlayerYieldFrom(-1, 1, 0, nullptr) == 2, "At, first match, normalization and no player");
    Check(r.GetYieldFrom(1, 0, &f.center) == 11 && r.GetYieldFrom(-1, 0, &f.center) == 0
        && r.GetYieldFrom(1, 0, nullptr) == 0, "political owner wrapper");
    Check(r.GetYieldFrom(1, 0, 0, 2) == 11 && r.GetYieldFrom(1, 0, f.center.location) == 11
        && r.GetYieldFrom(1, 0, 0, -1) == 0 && r.GetYieldFrom(1, 0, Simulation::PlotCoord{0, -1}) == 0,
        "improvement coordinate overloads use the political owner and reject off-map plots");
    f.plot.improvement = 1;
    Check(r.GetYield(f.center, 1, 0) == 0, "no improvement bonus without declared yield");
    type.changes.push_back({1, 0});
    Check(r.GetYield(f.center, 1, 0) == 40, "both prerequisite paths for zero base");
    type.changes[0].amount = 8388607;
    Check(r.GetYieldFrom(1, 0, &f.center) == -8388600, "fixed point sum wraps");
    f.plot.owner = -1;
    Check(r.GetYieldFrom(1, 0, &f.center) == 0 && r.GetYield(f.center, 0, 0) == 0,
          "fallback never substituted for improvement owner");
    type.appeal_yield = culture;
    type.appeal_percent = 75;
    auto values = std::make_shared<PropertyMap>();
    (*values)[culture] = {2, 2};
    auto improvement = std::make_shared<PropertyMap>();
    (*improvement)[yield_changes] = {10, 0, 0, values};
    auto root = std::make_shared<PropertyMap>();
    (*root)[improvement_properties] = {10, 0, 0, improvement};
    f.plot.properties = root;
    bool missing_appeal = false;
    try {
        (void)r.GetYield(f.center, 4, 0);
    } catch (const std::invalid_argument&) {
        missing_appeal = true;
    }
    Check(missing_appeal && r.GetYield(f.center, 4, 0, true) == 0,
          "missing appeal is required only on the reached path");
    int calls = 0;
    r.unowned_appeal = [&](const GameCore::Map::IInstance::Plot& plot) {
        Check(&plot == &f.center, "appeal input");
        ++calls;
        return -5;
    };
    Check(r.GetAppeal(f.center) == -5 && r.GetYield(f.center, 4, 0) == -1 && calls == 2,
          "unowned appeal truncates toward zero before property");
    f.plot.owner = 0;
    f.plot.appeal = -1;
    type.appeal_percent = -838860800;
    Check(r.GetAppeal(f.center) == -1 && r.GetYield(f.center, 4, 0) == -8388606 && calls == 2,
          "owned cache and fixed point conversion wrap");
    f.plot.appeal = 2;
    type.appeal_percent = limit;
    Check(r.GetYield(f.center, 4, 0) == 2, "appeal multiply wraps before signed division");
    f.plot.pillaged = true;
    Check(r.GetYield(f.center, 4, 0) == 0, "pillaged improvement skips properties and appeal");
}

void CheckAdjacency() {
    Fixture f;
    auto& r = f.rules;
    Adjacency row{"coast", {2, 1}};
    row.civic = row.tech = 0;
    row.obsolete_civic = row.obsolete_tech = 1;
    Check(!r.IsBonusValid(0, nullptr) && !r.IsBonusValid(0, &row), "unmet civic");
    f.civic_state.acquired[0] = true;
    Check(!r.IsBonusValid(0, &row), "unmet technology");
    f.tech_state.acquired[0] = true;
    f.civic_state.acquired[1] = true;
    Check(!r.IsBonusValid(0, &row), "obsolete civic");
    f.civic_state.acquired[1] = false;
    f.tech_state.acquired[1] = true;
    Check(!r.IsBonusValid(0, &row), "obsolete technology");
    f.tech_state.acquired[1] = false;
    f.defs.excluded = {{"else", 2}, {"coast", 1}};
    Check(!r.IsBonusValid(0, &row), "missing configured civilization");
    f.owner.civilization_traits = {2};
    f.owner.leader_traits = {1};
    Check(!r.IsBonusValid(0, &row), "excluded leader");
    f.owner.leader_traits = {2};
    f.owner.civilization_traits = {1};
    Check(!r.IsBonusValid(0, &row), "excluded civilization");
    f.owner.civilization_traits = {2};
    Check(r.IsBonusValid(0, &row), "eligible bonus");
    f.owner.revealed.emplace(25, 0xffff);
    f.owner.revealed->at(f.index(0)) = 0;
    f.owner.revealed->at(f.index(1)) = 1;
    f.neighbor(0).terrain = f.neighbor(1).terrain = 1;
    f.neighbor(0).feature = 1;
    f.neighbor(0).wonder = 1;
    f.neighbor(0).owner = 0;
    f.neighbor(0).city_id = 7;
    Check(!r.IsWonderComplete(f.neighbor(0)), "missing wonder building");
    f.buildings.SetBuildingLocation(1, f.index(0));
    Check(r.IsWonderComplete(f.neighbor(0)), "complete wonder by building ownership");
    f.plot.river = true;
    row.self = row.river = row.sea_resource = row.resource = row.wonder = row.natural_wonder = true;
    row.resource_class = "bonus";
    row.feature = row.terrain = 1;
    std::vector<Index> tiles{-1};
    Check(r.GetPlayerYieldFrom(0, &row, 2, &f.center, {}, &tiles) == 10
        && tiles == std::vector<Index>{-1, f.center.index, f.index(0), f.index(1)},
          "self, river, overlapping matches, artifact exclusion and tile order");
    row.tiles_required = 3;
    row.change.amount = -1;
    Check(r.GetPlayerYieldFrom(0, &row, 2, &f.center) == -4
        && r.GetPlayerYieldFrom(0, &row, -1, &f.center) == 0
        && r.GetPlayerYieldFrom(0, &row, 3, &f.center) == 0, "signed Q8 division before AsInt");
    row = {"district", {2, 1}};
    row.other_district = true;
    row.district = 1;
    DistrictState district{1, true};
    f.neighbor(2).district = &district;
    f.neighbor(3).district = &district;
    f.neighbor(2).owner = 0;
    Check(r.GetPlayerYieldFrom(0, &row, 2, &f.center) == 3, "specific district ignores owner");
    f.defs.districts[1].internal_only = true;
    Check(r.GetPlayerYieldFrom(0, &row, 2, &f.center) == 2, "internal-only excludes generic district");
    district.pillaged = true;
    Check(r.GetPlayerYieldFrom(0, &row, 2, &f.center) == 0, "pillaged real districts");
    const MapChange changes[]{{f.index(2), 1}, {f.index(3), 0}, {f.index(3), 1}, {f.index(4), 1}};
    const auto& target = *r.map.GetPlot(f.index(3));
    Check(!changes[0].MatchesOtherDistrictPlot(target) && changes[1].MatchesOtherDistrictPlot(target),
          "generic district predicate ignores district type");
    Check(changes[1].MatchesSpecificDistrictPlot(target) && !changes[3].MatchesSpecificDistrictPlot(target),
          "specific district predicate compares only the plot");
    Check(r.GetPlayerYieldFrom(0, &row, 2, &f.center, changes) == 3, "first change per plot");
    f.neighbor(5).improvement = 0;
    f.neighbor(5).pillaged = true;
    row = {"farm", {2, 5}};
    row.improvement = 0;
    tiles.clear();
    Check(r.GetPlayerYieldFrom(0, &row, 2, &f.center, {}, &tiles) == 0
        && tiles == std::vector<Index>{f.index(5)}, "pillaged tile included without yield");
    f.neighbor(5).pillaged = false;
    f.defs.adjacency = {row};
    f.defs.improvements[1].adjacency = {{0, 7}, {0, 7}, {-1, 8}};
    f.defs.improvements[1].changes = {{2, 1}};
    f.plot.improvement = 1;
    Check(r.GetPlayerBonusYieldFromModifiers(1, f.center, 2) == 0, "no game effects");
    std::string order;
    GameEffects::PlotYieldData data{nullptr, nullptr, GameCore::ImprovementTypes(-1)};
    data.ChangePlotYield(GameCore::YieldTypes(2), -2);
    PlotEffects effects{
        [&](const GameCore::Map::IInstance::Plot& plot, const CityState* city, Index type) {
            Check(plot.index == f.center.index && city == &r.cities[0] && type == 1, "effect arguments");
            order += 'a';
            return 9;
        },
        [&](Hash handle) -> const GameEffects::PlotYieldData& {
            Check(handle == 9, "effect lookup");
            order += 'g';
            return data;
        },
        [&](Hash handle) {
            Check(handle == 9, "effect removal");
            order += 'r';
        }};
    r.effects = &effects;
    Check(r.GetYield(f.center, 2, 0) == 11 && order.empty(), "duplicate adjacency, null output");
    Check(r.GetPlayerBonusYieldFromModifiers(1, f.center, 2) == -512 && order == "agr",
          "temporary effect lifetime");
    std::vector<Contribution> contributions;
    Check(r.GetYieldFrom(1, 2, &f.center, &contributions) == 9 && order == "agragr"
        && contributions.size() == 2 && contributions[1].id == 7
        && contributions[1].tiles == tiles, "contribution order and modifier branch");
}

void CheckGranary() {
    const Simulation::Map::LiveCityMap map{44, 26, true, false};
    GameCore::AI::ValueManager defs{types};
    defs.terrains = PlotRows::terrains({{111}, {112}});
    defs.terrain_changes = {{111, {food, 1}}, {112, {food, 2}}, {112, {production, 1}}};
    defs.districts = {{city_center}};
    GameCore::Map::Improvement::Yields rules{map, defs};
    Player owner;
    rules.players.slots[0] = {0, &owner};
    DistrictState center{0, true};
    const Index indices[]{502, 503, 501};
    Simulation::WorkerPlot plots[3]{};
    for (Index i = 0; i < 3; ++i) {
        auto& plot = rules.plots[indices[i]];
        plot.terrain = i == 0 ? 0 : 1;
        plot.owner = 0;
        plot.city_id = 9;
        plots[i].owner = 0;
        plots[i].location = map.GetPlotXY(indices[i]);
    }
    rules.plots[502].district = &center;
    const WorkerQuery query{rules, plots};
    const Simulation::WorkerYield yields[]{{0}, {1}, {2}, {3}, {4}, {5}};
    Simulation::City city{1, 3839};
    GameCore::City::Citizens citizens;
    citizens.plots.resize(3);
    constexpr Simulation::Economic standard{100};
    GameCore::Definition::Building_XP2 buildings[]{{1, 2, true}, {2, 0, false}};
    buildings[1].food.base = 1;
    Simulation::GrowthSources sources{buildings};
    sources.housing.fresh_water = true;
    std::array<Index, 3> plot_food{};
    sources.food.plot_food = plot_food;
    const auto resolve = [&] {
        for (Index i = 0; i < 3; ++i) {
            plot_food[i] = query(i, types.food, 0);
        }
        return GameCore::City::Growth::ResolveInputs(city, sources, citizens, standard);
    };
    const Simulation::WorkerInputs inputs{.city = {0, 9}, .plots = plots, .yields = yields,
        .food_surplus_q8 = [&] {
            return GameCore::City::Growth::GetFoodSurplus(city, resolve().food_yield_q8, standard);
        }, .yield_rules = &rules};
    citizens.DoFoundCity(city, inputs);
    Check(query(-1, 0, 0) == 0 && query(0, 1, -1) == 1 && query(2, 0, 0) == 2
        && citizens.GetPlotIndexWorkers(1) == 1 && citizens.GetPlotIndexWorkers(2) == 0,
          "first city index wins tie even though its map index is higher");
    Check(resolve().food_yield_q8 == 1024 && resolve().housing == 6, "initial Granary fixture");
    buildings[1].present = true;
    const Simulation::PopulationEffects effects{citizens, inputs};
    const auto first = resolve();
    Check(first.food_yield_q8 == 1280 && first.housing == 8, "completed Granary");
    GameCore::City::Growth::DoCityGrowth(city, first, standard, &effects);
    Check(city.population == 2 && city.growth.GetFood() == 767 && citizens.GetPlotIndexWorkers(2) == 1
        && resolve().food_yield_q8 == 1792, "callback resolves second plot from live yields");
    GameCore::City::Growth::DoCityGrowth(city, resolve(), standard, &effects);
    Check(city.growth.GetFood() == 1535, "Granary second activation");
}

} // namespace

namespace GameCore::AI {

struct CultureLifetimeTest {
    static void run() {
        Player::Instance player;
        player.player_signals = std::make_unique<Player::Signals>();
        constexpr std::string_view names[] = {
            "m_doneOffTurn", "m_priority", "m_favoredCivics", "m_favoredPolicies", "m_favoredResolutions",
            "m_favoredDiscussions", "m_managedContracts", "m_boostManager", "m_congressPseudoYieldPreferences",
            "m_pseudoYieldPreferences", "m_bestSlotPolicyValues", "m_nationalParkSpots", "m_numNaturalists",
            "m_mustChangePolicies", "m_greatWorkManager", "m_civicAnalyzers", "m_policyAnalyzers",
            "m_resolutionAnalyzers", "m_rockbandAnalyzers", "m_govtValues"
        };
        struct Observer final : Simulation::ArchiveSync {
            std::array<std::string_view, std::size(names)> released{};
            unsigned count = 0;
            bool detached = false;
            void Release(FAutoArchive&, const FAutoArchive::Variable& field) noexcept override {
                if (count < released.size()) released[count++] = field.name;
            }
            void Detach(FAutoArchive& archive) noexcept override { detached = archive.variables.empty(); }
        } observer;
        {
            CultureAi fresh;
            auto& archive = fresh.m_syncArchive;
            const auto& fields = archive.variables;
            Check(archive.owner == &fresh && archive.header.m_typeName == "AI::CultureAi" &&
                  fields.size() == std::size(names), "culture archive owner and field count");
            for (unsigned i = 0; i < fields.size(); ++i)
                Check(fields[i].name == names[i] && fields[i].value && !fields[i].dirty, "ordered clean fields");
            Check(*static_cast<const Control::ControlPriority*>(fields[1].value) == Control::ControlPriority{2} &&
                  fields[14].value == &fresh.greatWorkManager() && fields[18].value == &fresh.GetRockBandDestinations(),
                  "archive borrows live job and results");
            archive.sync = &observer;
            player.id = 3;
            player.ever_alive = true;
            fresh.m_player = &player;
            fresh.InitArchive();
            Check(archive.GetID() == Player::ComponentID{PlayerTypes{3}, 0, Player::ComponentID::AI_CULTURE}.GetBits(),
                  "participating culture component ID");
            fresh.Uninitialize();
            for (unsigned i = 0; i < fields.size(); ++i)
                Check(fields[i].dirty == (i >= 6 && i != 12 && i != 13), "teardown edits only cleared fields");
        }
        Check(observer.detached && observer.count == std::size(names) &&
              std::equal(std::begin(names), std::end(names), observer.released.rbegin()),
              "reverse field release precedes culture archive detach");
        CultureAi ai;
        Check(ai.m_player.IsNULL() && !ai.m_changingGovernment, "unbound Culture AI");
        auto& manager = ai.greatWorkManager();
        Check(manager.m_player.IsNULL() && !manager.m_doneOffTurn && !manager.m_requests.size() &&
              !manager.m_greatWorkValues.size() && !manager.m_workingGreatWorkValues.size(),
              "great work manager starts empty");
        manager.m_requests.push_back(Player::Operations::Request{});
        manager.m_doneOffTurn = true;
        manager.workingGreatWorkValues().push_back(Q8::FromRaw(13));
        manager.DoTurnActivate();
        manager.Initialize(&player);
        Check(manager.m_player.get() == &player && !manager.m_doneOffTurn && !manager.m_requests.size() &&
              manager.GetGreatWorkValue(GreatWorkListIndex{0}).raw == 13, "binding only resets turn state");
        ai.m_player = &player;
        auto& civic = player.GetSignals().civic_completed;
        ai.m_civicCompletedSignal = civic.SubscribeHandle([](int) {});
        ai.Uninitialize();
        Check(civic.Empty() && ai.m_syncArchive.GetID() == UINT32_MAX && ai.m_player.IsNULL() &&
              manager.m_player.IsNULL() && manager.GetGreatWorkValue(GreatWorkListIndex{0}).raw == 13 &&
              manager.workingGreatWorkValues()[0].raw == 13, "uninitialize detaches and retains both value lists");

        BoostManager boosts;
        Check(!boosts.m_allowedActiveBoosts && !boosts.m_managedBoosts.size() && !boosts.m_supportFunctions.size(),
              "no active boosts at construction");
        boosts.m_player = &player;
        boosts.m_allowedActiveBoosts = 2;
        boosts.m_managedBoosts.push_back({7, 13});
        boosts.m_supportFunctions.push_back({});
        boosts.Uninitialize();
        Check(!boosts.m_player && !boosts.m_allowedActiveBoosts && !boosts.m_managedBoosts.size() &&
              !boosts.m_supportFunctions.size(), "boost teardown clears both lists and detaches the player");

        const auto check_job = []<class T>() {
            auto analyzer = std::make_unique<T>();
            Check(!analyzer->m_analyzers && !analyzer->m_isUpdated, "unbound analysis job");
            std::unique_ptr<Platform::Job> job = std::move(analyzer);
        };
        check_job.operator()<CivicAnalyzer>();
        check_job.operator()<PolicyAnalyzer>();
        check_job.operator()<ResolutionAnalyzer>();
        check_job.operator()<RockBandAnalyzer>();
        auto& rock = ai.m_threadedRockbandAnalyzer;
        auto& resolutions = ai.m_threadedResolutionAnalyzer;
        rock.Execute(3);
        resolutions.Execute(3);
        Check(rock.m_isUpdated && resolutions.m_isUpdated, "unbound jobs finish without rows");
        rock.ResetTurn();
        resolutions.ResetTurn();
        Check(!rock.m_isUpdated && !resolutions.m_isUpdated, "analysis reset clears both completion flags");
        RockBandAnalysis::Rows rows;
        ResolutionAnalysis::Rows votes;
        auto& row = rows.emplace_back();
        row.BestUnit() = 73;
        row.Initialize(PlayerTypes{4}, PlotCoord{3, 6}, Q8::FromRaw(401), DistrictTypes{7}, ImprovementTypes{8}, true);
        const auto& view = std::as_const(rows)[0];
        Check(view.BaseValue().raw == 401 && view.Location() == PlotCoord{3, 6} && view.Opponent() == PlayerTypes{4} &&
              view.IsNationalPark() && view.District() == DistrictTypes{7} && view.Improvement() == ImprovementTypes{8} &&
              view.BestUnit() == UINT32_MAX && &view.BestUnit() == &row.BestUnit(), "venue initialization resets assignment");
        rock.Initialize(rows, PlayerTypes{3});
        resolutions.Initialize(votes);
        rock.Execute(4);
        resolutions.Execute(4);
        Check(rock.m_isUpdated && resolutions.m_isUpdated && rows.empty(),
              "bound jobs complete and clear stale venues in a detached world");
        std::unique_ptr<Platform::Job> job = std::make_unique<CultureAi_GreatWorks>();
    }
};

} // namespace GameCore::AI

int main() {
    try {
        GameCore::AI::CultureLifetimeTest::run();
        CheckGreatWorkValues();
        CheckResourceValues();
        CheckResourceIndex();
        CheckResourceDefinition();
        CheckPlotYieldData();
        CheckYieldContributions();
        CheckBoundDefinitions();
        CheckTerrainDefinition();
        CheckFeatureDefinition();
        CheckNamesAndPlayers();
        CheckCachedPlot();
        CheckProperties();
        CheckVisibility();
        CheckBase();
        CheckDistricts();
        CheckDrought();
        CheckLateBonuses();
        CheckBonuses();
        CheckAdjacency();
        CheckGranary();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}

// XP2 test 0x21c2ee0 ValueManager::Value
// XP2 test 0x21cfab0 ValueManager::Value
// XP2 test 0x21d0010 ValueManager::Value

// XP2 test 0x27f82e0 Instance::Update
// XP2 test 0x27f8300 Instance::SetCachedProperties
// XP2 test 0x27f8460 Instance::Update
// XP2 test 0x27f8470 Instance::Fill
// XP2 test 0x27f8690 Instance::Fill
// XP2 test 0x27f8890 Instance::Fill
// XP2 test 0x27f8990 Instance::Fill
// XP2 test 0x27f8a40 Instance::Fill
// XP2 test 0x27f8a60 Instance::Fill
// XP2 test 0x27f8b90 Instance::GetDynamicProperties
// XP2 test 0x27f8bd0 Instance::GetMap
// XP2 test 0x27f8be0 Instance::EditMap




// XP2 test 0x2a409a0 Yields::GetAdjacencyBonusTooltip
