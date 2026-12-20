#include "Simulation/FoundCity/Parameters.hpp"
#include "Simulation/CityTransfer/Roster.hpp"
#include "GameCore/Map/Instance.hpp"
#include "PlotRows.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "Simulation/FoundCity/CityHexspace.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/City/Growth.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "PlayerAmountEffectFixture.hpp"
#include "AmountEffectFixture.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "GameEffects/Effects/Resources.hpp"
#include "GameCore/Map/Resource/Builder.hpp"

#include <iostream>
#include <stdexcept>

namespace {

using namespace Simulation;
using namespace Simulation::ResourceModifiers;
namespace py = PlotYield;

constexpr std::uint32_t bonus = 0xa3fcd07b, luxury = 0xa9f06a65, strategic = 0xc163880a;
const GameCore::Definition::Resource_Consumption mine{true, 0, 2, 50};

void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

using Rule = GameCore::Definition::Resource_Consumption;

void resourceRows(std::initializer_list<std::pair<const char*, std::optional<Rule>>> rows) {
    using namespace GameCore::Definition;
    auto& resources = const_cast<ResourceCollection&>(GameCore::Definitions::GetResourceDefinitions());
    auto& rules = const_cast<Resource_ConsumptionCollection&>(GameCore::Definitions::GetResource_ConsumptionDefinitions());
    for (const auto& [name, rule] : rows) {
        auto resource = std::make_unique<Resource>();
        resource->SetResourceType(name);
        resource->collection_index = resources.size();
        resources.push_back(std::move(resource));
    }
    // Consumption order deliberately differs from resource order.
    for (auto it = rows.end(); it != rows.begin();) {
        const auto& [name, rule] = *--it;
        if (!rule) continue;
        auto consumption = std::make_unique<Rule>(*rule);
        consumption->SetResourceType(name);
        consumption->SetCollectionIndex(rules.size());
        rules.push_back(std::move(consumption));
    }
}

template<class Effect>
GameEffects::ModifierEffectReference product(Test::PlayerAmountFixture& f, const char* amount, const char* type = nullptr) {
    f.definition->arguments.clear();
    if (amount) f.definition->arguments.push_back({"Amount", amount});
    if (type) f.definition->arguments.push_back({"ResourceType", type});
    GameEffects::Factories::EffectFactory<Effect> factory;
    auto result = factory.Create(f.params);
    check(result && result->SupportsRemove() && !result->Apply(f.owner, 0) && !result->Remove(f.owner, 0),
          "resource factory requires a compatible subject");
    return result;
}

struct Fixture : Test::PlayerAmountFixture {
    Fixture() {
        defs.resources = PlotRows::resources({{400, bonus, "bonus"}, {401, strategic, "strategic"}, {402, luxury, "luxury"},
                          {403, py::artifact_class, "artifact"}, {404, 99, "other"}});
        viewer.unlocked.assign(5, true);
        defs.conditions.push_back(py::Condition{401, true});
        cities.BindPlotYields(yields);
        cities.Initialize(city, {});
        city.identity.location = {5, 6};
    }

    py::Plot& place(Id index, Id resource, Id improvement = -1, WorkerCityID working = {0, 42}) {
        const auto* p = FoundCity::CityHexspace::GetPlotFromCityIndex(map, city, index);
        auto& owner = cities.plots.at(p->index);
        owner.owner = working.owner;
        owner.SetWorkingCity(working.owner, working.id);
        auto& tile = yields.plots.at(p->index);
        tile.resource = resource;
        tile.improvement = improvement;
        return tile;
    }
};

void city_state() {
    Fixture f;
    auto& c = f.city;
    auto& r = c.EditResources();
    check(&r == &c.GetResources() && &r.GetCity() == &c && c.yields->resources == &r &&
          c.GetTrade().resources == &r && c.growth.amenities.area == &*r.area, "live component bindings");
    r.by_count[0] = 3;
    r.by_count[-1] = 8;
    r.by_type[0] = -7;
    r.by_type[6] = -4;
    check(r.GetResourceYieldByCount(0) == 3 && r.GetYieldByNumberOfResources(0) == -7 &&
          r.GetResourceYieldByCount(99) == 8 && r.GetYieldByNumberOfResources(-1) == -4,
          "resource yield lists have independent fallback cells");
    r.ChangeHarvestBonusModifier(INT32_MAX);
    r.ChangeHarvestBonusModifier(1);
    r.ChangeExtraAccumulationModifier(-2);
    r.ChangeExtraAccumulationForStrategicDiversityModifier(6);
    r.ChangeExtraAccumulationSpecificResourceModifier(1, 4);
    r.ChangeExtraAccumulationSpecificResourceModifier(1, -9);
    r.ChangeExtraAccumulationTerrainModifier(2, 75);
    r.ChangeExtraAmenityModifier(3);
    check(r.GetHarvestBonusModifier() == INT32_MIN && r.extra == -2 && r.diversity_bonus == 6 &&
          r.specific_modifiers == std::vector{0, -5, 0, 0, 0} && r.terrain_modifiers == std::vector{0, 0, 75},
          "signed counters and independent modifier slots");
    f.cities.Initialize(c, {});
    check(r.GetHarvestBonusModifier() == INT32_MIN && r.by_type[0] == -7 && r.specific_modifiers[1] == -5 &&
          c.growth.amenities.GetExtraAmenityModifier() == 3, "binding world data preserves resource state");
    f.defs.terrains.resize(1);
    f.defs.resources.resize(7);
    r.Initialize(c, f.cities.plots);
    check(!r.GetHarvestBonusModifier() && !r.extra && !r.diversity_bonus &&
          !c.growth.amenities.GetExtraAmenityModifier() && r.specific_modifiers == std::vector<Id>(7) &&
          r.terrain_modifiers == std::vector<Id>(1) && r.by_count.values == std::vector<Id>(6) &&
          r.by_type.values == std::vector<Id>(6) && !r.by_count.fallback && !r.by_type.fallback,
          "reinitialize all counters and lists in current definition order");
    check(!f.gameplay.GetCallCount() && !f.map_rng.GetCallCount(), "no initialization draw");
}

void local_counts() {
    Fixture f;
    auto& r = f.city.EditResources();
    auto& y = *f.city.yields;
    f.yields.cities.push_back({{1, 42}});
    f.yields.cities.push_back({{0, 43}});
    f.place(0, 0, 3);
    f.place(1, 0, 8);
    f.place(2, 1);
    auto& lux = f.place(3, 2, 4);
    f.place(4, 2, 2).pillaged = true;
    f.place(5, 3);
    f.place(6, 4);
    f.place(7, 1, -1, {1, 42});
    f.place(8, 2, 4, {0, 43});
    f.place(9, 2, 4, {0, 44});
    check(r.CountLocalResources(bonus) == 2 && r.CountLocalResources(strategic) == 2 &&
          r.CountLocalResources(luxury) == 2 && r.CountLocalResources(py::artifact_class) == 1 &&
          !r.CountLocalResources(99), "visible deposits include pillaged tiles and same ID across owners");
    const Trade::ModifierCounts counts{f.city.GetTrade(), f.city.GetTrade()};
    check(counts.DestinationStrategic() == 2 && counts.DestinationLuxury() == 2 &&
          counts.OriginBonus() == 2 && counts.OriginLuxury() == 2 && counts.OriginStrategic() == 2,
          "resource classes reach route bonuses");
    f.viewer.unlocked[1] = false;
    check(!counts.DestinationStrategic() && !counts.OriginStrategic(), "city owner's visibility");
    y.local_resources = {99};
    r.by_count[0] = 2;
    r.by_type[0] = 3;
    check(y.GetCalculatedResourceYieldByCount(0) == 10 && y.GetCalculatedYieldByNumberOfResources(0) == 6,
          "two improved bonus deposits and one luxury contribute squared and distinct counts");
    auto extra = Simulation::Test::CreateAmount<GameEffects::Effects::AdjustCityExtraAmenityForLuxuryDiversity>(f, "2.99609375");
    auto& amenities = f.city.growth.amenities;
    auto& dirty = Test::ComponentDirty(f, "m_kResources");
    dirty = false;
    check(extra->Apply(f.subject, 0) && dirty &&
          GameCore::City::Growth::GetAmenitiesFromLuxuries(amenities) == 2, "one improved local luxury");
    lux.pillaged = true;
    check(y.GetCalculatedResourceYieldByCount(0) == 8 && y.GetCalculatedYieldByNumberOfResources(0) == 3 &&
          counts.DestinationLuxury() == 2 && !GameCore::City::Growth::GetAmenitiesFromLuxuries(amenities),
          "pillage changes improvement queries while trade retains the visible class");
    dirty = false;
    check(extra->Remove(f.subject, 0) && dirty && !amenities.GetExtraAmenityModifier(), "remove luxury modifier");
    f.city.identity.location = {0, 0};
    check(!r.CountLocalResources(luxury), "missing clipped plots are skipped");
}

void harvest_effects() {
    Fixture f;
    GameCore::Map::Player::Visibility::Manager sight{f.game};
    Harvest::World harvest{f.builder, sight};
    f.world.harvest = &harvest;
    f.techs.definitions.resize(1);
    f.culture.definitions.resize(1);
    f.plot.resource = 0;
    harvest.resources[0] = {{py::food, 20}};
    GameCore::Player::Resources player{Economic{100}, {std::nullopt}};
    f.builder.players[0].stock = &player;
    player.ChangePreventHarvestResource(-1);
    check(!player.IsPreventHarvestResource(), "a negative restriction permits harvesting");
    GameCore::Player::Influence influence;
    PlayerUpkeep upkeep{f.techs, f.roster.grants.techs, f.roster.grants.treasury, f.culture,
                        f.roster.grants.culture, influence, player};
    f.roster.manager.upkeep = &upkeep;
    f.game.players[0].id = 0;
    auto recipient = f.objects.MakeObject(&f.game.players[0]);
    using Ban = GameEffects::Effects::AdjustPlayerPreventHarvestResource;
    auto block = Test::CreateAmount<Ban>(f, "true", "Enable");
    auto allow = Test::CreateAmount<Ban>(f, nullptr);
    check(block->Apply(recipient, 0) && !player.IsPreventHarvestResource() &&
          block->Apply(recipient, 1) && player.IsPreventHarvestResource() &&
          !harvest.CanPlayerHarvestResource(f.p, 0, true, true) &&
          !f.world.CanPlayerHarvestResource(f.p, 0, true, true), "stacked prohibition before preview");
    check(allow->Apply(recipient, 0) && harvest.CanPlayerHarvestResource(f.p, 0, true, true) &&
          allow->Remove(recipient, 0) && player.IsPreventHarvestResource() && block->Remove(recipient, 1) &&
          !player.IsPreventHarvestResource() && block->Remove(recipient, 0) &&
          harvest.CanPlayerHarvestResource(f.p, 0, true, true), "false Enable subtracts and removal restores");
    auto effect = Simulation::Test::CreateAmount<GameEffects::Effects::AdjustCityResourceHarvestBonus>(f, "25.00390625");
    check(effect->Apply(f.subject, 0) &&
          harvest.CalculateHarvestYield(20, 0, *f.p) == 25 && effect->Remove(f.subject, 0) &&
          harvest.CalculateHarvestYield(20, 0, *f.p) == 20, "harvest scales from live city amount");
    f.definition->arguments = {{"Amount", "-0.00390625"}};
    check(effect->Initialize(f.params) && effect->Apply(f.subject, 0) &&
          harvest.CalculateHarvestYield(20, 0, *f.p) == 19 && effect->Remove(f.subject, 0),
          "negative Q8 fraction rounds down before applying the percentage");
    check(!f.gameplay.GetCallCount() && !f.map_rng.GetCallCount(), "no preview draw");
}

void extraction() {
    Fixture f;
    auto& c = f.city;
    auto& tile = f.place(1, 1, 2);
    auto common = Simulation::Test::CreateAmount<GameEffects::Effects::AdjustCityExtraAccumulate>(f, "1");
    auto diversity = Simulation::Test::CreateAmount<GameEffects::Effects::AdjustCityExtraAccumulateForStrategicDiversity>(f, "2");
    resourceRows({{"RESOURCE_WHEAT", {}}, {"RESOURCE_IRON", mine}, {"RESOURCE_SILVER", Rule{false, 0, 2, 5}},
                  {"RESOURCE_COAL", mine}, {"RESOURCE_OIL", mine}});
    auto specific = product<GameEffects::Effects::AdjustCityExtraAccumulateSpecificResource>(f, "3", "RESOURCE_IRON");
    auto row = std::make_unique<GameCore::Definition::Terrain>();
    row->SetTerrainType("TERRAIN_DESERT");
    row->SetCollectionIndex(2);
    const_cast<GameCore::Definition::TerrainCollection&>(GameCore::Definitions::GetTerrainDefinitions()).push_back(std::move(row));
    f.definition->arguments = {{"TerrainType", "TERRAIN_DESERT"}, {"Amount", "50.75"}};
    auto terrain = GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraAccumaltionTerrainModifier>().Create(f.params);
    check(common->Apply(f.subject, 0) &&
          diversity->Apply(f.subject, 0) &&
          specific->Apply(f.subject, 0) &&
          terrain && terrain->Apply(f.subject, 0),
          "install general, diversity, specific and terrain amounts");
    const GameCore::Definition::Resource defs[]{{}, {}, {}, PlotRows::resource({.present = false}), {}};
    auto& player = f.resources;
    player = GameCore::Player::Resources{Economic{100}, {std::nullopt, mine, Rule{false, 0, 2, 5}, mine, mine}, defs};
    using Policy = GameEffects::Effects::AdjustPlayerResourceAccumulationModifier;
    auto one = product<Policy>(f, "2", "RESOURCE_SILVER");
    auto all = product<Policy>(f, "1");
    auto& resources = const_cast<GameCore::Definition::ResourceCollection&>(GameCore::Definitions::GetResourceDefinitions());
    auto absent = std::move(resources.m_Definitions[3]);
    check(all->Apply(f.recipient, 0) &&
          !player.GetExtraAccumulationModifier(0) && player.GetExtraAccumulationModifier(1) == 1 &&
          !player.GetExtraAccumulationModifier(2) && !player.GetExtraAccumulationModifier(3) &&
          player.GetExtraAccumulationModifier(4) == 1, "all filters null, missing and nonaccumulating rows");
    check(one->Apply(f.recipient, 0) &&
          player.GetExtraAccumulationModifier(2) == 2 && one->Remove(f.recipient, 0) &&
          !player.GetExtraAccumulationModifier(2), "specific row bypasses accumulation filter");
    ResourcePlot deposit{.visible_resource = 1, .compatible_improvement = true, .specific_bonus = 100};
    const ResourceCity view{.purchased_plots = {&deposit, 1}, .live = &c.GetResources()};
    deposit.terrain = ResourceTerrain{2, &view};
    player.DoTurnActivate({&view, 1});
    check(player.GetResourceAccumulationPerTurn(1) == 14 * 256, "ceil of (2 + 1 + 1 + 3 + 2) times 1.5");
    tile.pillaged = true;
    player.DoTurnActivate({&view, 1});
    check(player.GetResourceAccumulationPerTurn(1) == 11 * 256, "second activation uses updated diversity");
    check(all->Remove(f.recipient, 0) && common->Remove(f.subject, 0) && specific->Remove(f.subject, 0) && terrain->Remove(f.subject, 0) &&
          diversity->Remove(f.subject, 0) && !view.GetExtraAccumulationForStrategicDiversityModifier() &&
          !player.GetExtraAccumulationModifier(4), "undo all modifiers");
    player.DoTurnActivate({&view, 1});
    check(player.GetResourceAccumulationPerTurn(1) == 512 && player.GetAvailableResourceAmount(1) == 27,
          "unchanged view sees removal on next activation");
}

void caps() {
    const GameCore::Definition::Resource defs[]{{}, {}, {}, PlotRows::resource({.present = false}), {}};
    GameCore::Player::Resources player{Economic{67}, {mine, GameCore::Definition::Resource_Consumption{false, 0, 0, 10},
        GameCore::Definition::Resource_Consumption{true, 0, 0, 0}, mine, std::nullopt}, defs};
    Test::PlayerAmountFixture f{nullptr, &player};
    resourceRows({{"RESOURCE_IRON", mine}, {"RESOURCE_COAL", Rule{false, 0, 0, 10}},
                  {"RESOURCE_OIL", Rule{true, 0, 0, 0}}, {"RESOURCE_NITER", mine}, {"RESOURCE_WHEAT", {}}});
    std::vector<std::array<Id, 3>> reports;
    f.upkeep.resource_effects.report_change = [&](Id type) {
        reports.push_back({type, player.GetResourceStockpileCap(0), player.GetResourceStockpileCap(1)});
    };
    using Cap = GameEffects::Effects::AdjustPlayerResourceStockpileCap;
    auto zero = product<Cap>(f, "0.99609375");
    check(!zero->Apply(f.recipient, 0) && !zero->Remove(f.recipient, 0), "zero amount rejects both paths");
    auto all = product<Cap>(f, "5");
    auto coal = product<Cap>(f, "5", "RESOURCE_COAL");
    auto oil = product<Cap>(f, "2", "RESOURCE_OIL");
    auto missing = product<Cap>(f, "2", "RESOURCE_NITER");
    auto wheat = product<Cap>(f, "2", "RESOURCE_WHEAT");
    auto& resources = const_cast<GameCore::Definition::ResourceCollection&>(GameCore::Definitions::GetResourceDefinitions());
    auto absent = std::move(resources.m_Definitions[3]);
    for (const auto& cap : {oil, missing, wheat})
        check(cap->Apply(f.recipient, 0) && cap->Remove(f.recipient, 0), "unavailable cap succeeds without reporting");
    check(reports.empty() && !player.GetResourceStockpileCap(2), "empty and zero caps unchanged");
    check(all->Apply(f.recipient, 0) && all->Remove(f.recipient, 0) &&
          coal->Apply(f.recipient, 0) && coal->Remove(f.recipient, 0), "all and specific modifiers");
    check(reports == std::vector<std::array<Id, 3>>{{-1, 36, 9}, {-1, 32, 5}, {1, 32, 8}, {1, 32, 4}},
          "one post-update report per effect, each signed change scales separately");
    resources.clear();
    check(all->Apply(f.recipient, 0) && reports.size() == 5 && reports.back()[0] == -1,
          "empty all-resources path still reports");
}

void imports() {
    GameCore::Player::Resources player{Economic{100}, {mine, std::nullopt}};
    GameCore::Player::Treasury treasury{0};
    TreasuryInputs gold;
    Deals::Player owner{treasury, gold, player};
    int starts = 0;
    owner.import_started = [&](Id type, Id amount) {
        check(type == 1 && amount == 2 && !player.HasResource(1, ResourceOwnership::Imported), "signal before import");
        ++starts;
    };
    Test::PlayerAmountFixture live{nullptr, &player};
    resourceRows({{"RESOURCE_IRON", mine}, {"RESOURCE_SILVER", {}}});
    live.catalog.deal_context.players.emplace(0, owner);
    live.upkeep.deals.emplace(live.catalog.deals, 0);
    auto imported = product<GameEffects::Effects::AdjustPlayerFreeResourceImport>(live, "2.99609375", "RESOURCE_SILVER");
    check(imported->Apply(live.recipient, 0) && player.GetAvailableResourceAmount(1) == 2 &&
          imported->Remove(live.recipient, 0) && !player.GetAvailableResourceAmount(1) && starts == 1,
          "import changes available luxury immediately");
    live.upkeep.deals.reset();
    check(imported->Apply(live.recipient, 0) && player.GetAvailableResourceAmount(1) == 2 &&
          imported->Remove(live.recipient, 0) && !player.GetAvailableResourceAmount(1), "standalone stock import");
    using Hattusa = GameEffects::Effects::AdjustPlayerFreeResourceImportExtraction;
    auto rate = product<Hattusa>(live, "2", "RESOURCE_IRON");
    auto missing = product<Hattusa>(live, "4");
    check(missing->Apply(live.recipient, 0) && !player.GetResourceImportedExtracted(0) &&
          missing->Remove(live.recipient, 0), "unspecified imported extraction skips the sentinel");
    check(rate->Apply(live.recipient, 0) &&
          player.GetResourceImportedExtracted(0) == 2 && !player.GetAvailableResourceAmount(0), "deferred extraction");
    player.DoTurnActivate({});
    check(rate->Remove(live.recipient, 0) && !player.GetResourceImportedExtracted(0) && player.GetAvailableResourceAmount(0) == 2,
          "rate reversal preserves extracted stock");
    Simulation::Test::CheckBoolean<GameEffects::Effects::AdjustPlayerFullAccessOneStrategic>(
        live, live.recipient, "Access", false, [&] { return player.IsFullAccessOneStrategic(); });
}

void amenities() {
    const GameCore::Definition::Resource defs[]{PlotRows::resource({.class_name = "RESOURCECLASS_LUXURY", .happiness = 2}), PlotRows::resource({.class_name = "RESOURCECLASS_BONUS"})};
    GameCore::Player::Resources player{defs};
    player.ChangeResourceAmount(0, ResourceOwnership::Owned, 1);
    Simulation::Test::PlayerAmountFixture live{nullptr, &player};
    resourceRows({{"RESOURCE_SILVER", {}}, {"RESOURCE_WHEAT", {}}});
    auto ban = product<GameEffects::Effects::AdjustPlayerBanResource>(live, nullptr, "RESOURCE_SILVER");
    auto no_cap = product<GameEffects::Effects::AdjustPlayerNoCapResource>(live, nullptr, "RESOURCE_WHEAT");
    check(ban->Apply(live.recipient, 0) && !player.CanAccessResourceForAmenities(0) &&
          no_cap->Apply(live.recipient, 0) && player.IsNoCapResource(1) &&
          ban->Remove(live.recipient, 0) && player.CanAccessResourceForAmenities(0) && no_cap->Remove(live.recipient, 0) &&
          !player.IsNoCapResource(1), "independent ban and allocation cap counters");
    auto a = Simulation::Test::CreateAmount<GameEffects::Effects::AdjustPlayerOwnedLuxuryAmenities>(live, "2.00390625");
    auto b = Simulation::Test::CreateAmount<GameEffects::Effects::AdjustPlayerOwnedBonusResourceAmenities>(live, "-0.00390625");
    auto& events = live.upkeep.resource_effects;
    std::vector<std::array<Id, 2>> changes;
    events.allocate_luxuries = [&] {
        changes.push_back({player.GetExtraAmenitiesPerOwnedLuxuryResource(), player.GetExtraAmenitiesPerOwnedBonusResource()});
    };
    check(a->Apply(live.recipient, 0) &&
          b->Apply(live.recipient, 0) && a->Remove(live.recipient, 0) && b->Remove(live.recipient, 0) &&
          changes == std::vector<std::array<Id, 2>>{{2, 0}, {2, -1}, {0, -1}, {0, 0}},
          "each change is visible to immediate luxury allocation");
}

void immediate_grants() {
    Fixture f;
    auto& account = f.resources;
    account = GameCore::Player::Resources{Economic{100}, {std::nullopt, mine, std::nullopt, std::nullopt, std::nullopt}};
    GameCore::Player::Resources next{Economic{100}, {std::nullopt}};
    PlayerUpkeep nextUpkeep{f.techs, f.roster.grants.techs, f.roster.grants.treasury, f.culture,
                            f.roster.grants.culture, f.influence, next};
    f.game.players[1].id = 1;
    f.game.player_to_index[1] = f.game.player_to_id[1] = 1;
    f.processor.players[1].valid = true;
    f.game.players[1].upkeep = &nextUpkeep;
    resourceRows({{"RESOURCE_WHEAT", {}}, {"RESOURCE_IRON", mine}});
    GameCore::Map::Instance map{f.map, f.world};
    f.game.map_instance = &map;
    std::vector<Id> changes;
    f.upkeep.resource_effects.amount_changed = [&](Id id, ResourceOwnership kind, Id delta) {
        check(kind == ResourceOwnership::Owned, "grant goes to owned stock");
        changes.insert(changes.end(), {id, delta});
    };
    using CityGrant = GameEffects::Effects::GrantFreeResourceInCity;
    auto missing = product<CityGrant>(f, nullptr);
    check(missing->Apply(f.subject, 0) && missing->Remove(f.subject, 0) && changes.empty(), "missing resource ignored");
    auto city = product<CityGrant>(f, "1.99609375", "RESOURCE_WHEAT");
    check(city->Apply(f.subject, 0) && account.Stock()[0].amounts[0] == 1, "immediate grant");
    f.city.key.owner = 1;
    auto typed = std::static_pointer_cast<CityGrant>(city);
    check(typed->Remove(&f.city) && next.Stock()[0].amounts[0] == -1 &&
          account.Stock()[0].amounts[0] == 1, "remove resolves current owner");

    auto& unit = f.grants.State(0).units.try_emplace(65536, 0, 0, 65536).first->second;
    unit.operations.location = Initialization::invalid;
    auto deposit = Test::CreateAmount<GameEffects::Effects::GrantFreeResourceFromUnitPlot>(f, "2.99609375");
    auto subject = f.objects.MakeObject(&unit);
    check(!deposit->Apply(subject, 0), "unplaced unit");
    unit.operations.location = f.p->location;
    f.plot.resource = 1;
    f.plot.owner = 1;
    f.viewer.unlocked[1] = false;
    check(!deposit->Apply(subject, 0) &&
          changes == std::vector{0, 1}, "unit owner cannot see the resource");
    f.game.allocation = f.game.lists.alive = f.game.lists.ever_alive = {0};
    f.processor.players[0].valid = f.processor.players[0].alive = true;
    GameCore::Map::Player::Visibility::Manager sight{f.game};
    sight.Initialize(16, 12, true, false);
    GameCore::Map::Resource::Builder reveal{f.game, sight, f.yields};
    ResourceReveal::Resources resources{reveal, f.builder, 0, f.viewer};
    Id calls = 0;
    resources.unlocked = [&](Id owner, Id id) {
        check(owner == 0 && id == 1 && f.viewer.unlocked[id], "visibility before unlock");
        ++calls;
    };
    f.upkeep.research_effects.resources = &resources;
    using Visibility = GameEffects::Effects::GrantFreeResourceVisibility;
    auto visibility = Test::CreateAmount<Visibility>(f, nullptr);
    check(!visibility->Apply(f.recipient, 0) && calls == 0, "unknown resource remains hidden");
    f.definition->arguments = {{"ResourceType", "RESOURCE_IRON"}};
    check(visibility->Initialize(f.params) && !visibility->Apply(f.recipient, 0) &&
          !visibility->Apply(f.recipient, 0) && calls == 1 && !visibility->Remove(f.recipient, 0) &&
          !visibility->SupportsRemove() && f.viewer.unlocked[1], "one permanent unlock");
    check(!deposit->Apply(subject, 0) && !deposit->Remove(subject, 0) && !deposit->SupportsRemove() &&
          changes == std::vector{0, 1, 1, 2} && account.Stock()[1].amounts[0] == 2 &&
          !account.GetFreeResourcesExtracted(1) && !f.gameplay.calls,
          "visible foreign deposit grants owned stock without improvements, extraction or RNG");
}

void grants() {
    GameCore::Player::Resources player{Economic{100}, {mine, std::nullopt, Rule{false, 0, 1, 3}, mine}};
    Test::PlayerAmountFixture f{nullptr, &player};
    resourceRows({{"RESOURCE_OIL", mine}, {"RESOURCE_SILVER", {}}, {"RESOURCE_WHEAT", Rule{false, 0, 1, 3}},
                  {"RESOURCE_COAL", mine}});
    using Grant = GameEffects::Effects::GrantPlayerFreeResourceExtracted;
    using CityGrant = GameEffects::Effects::GrantFreeResourceExtracted;
    auto all = product<Grant>(f, "2.00390625");
    auto city = product<CityGrant>(f, "1", "RESOURCE_OIL");
    check(all->Apply(f.recipient, 0) && player.GetFreeResourcesExtracted(0) == 2 &&
          player.GetFreeResourcesExtracted(3) == 2 && !player.GetFreeResourcesExtracted(1) &&
          !player.GetFreeResourcesExtracted(2), "player grant filters by consumption");
    check(city->Apply(f.subject, 0) && player.GetFreeResourcesExtracted(0) == 3,
          "city grant stacks on the current owner");
    player.DoTurnActivate({});
    check(city->Remove(f.subject, 0) && all->Remove(f.recipient, 0) && !player.GetFreeResourcesExtracted(0) &&
          player.GetAvailableResourceAmount(0) == 3 && player.GetAvailableResourceAmount(3) == 2,
          "both grant reversals preserve stock");
    auto silver = product<Grant>(f, "1", "RESOURCE_SILVER");
    auto cityAll = product<CityGrant>(f, "1");
    check(silver->Apply(f.recipient, 0) && player.GetFreeResourcesExtracted(1) == 1 &&
          silver->Remove(f.recipient, 0) && cityAll->Apply(f.subject, 0) &&
          player.GetFreeResourcesExtracted(3) == 1 && cityAll->Remove(f.subject, 0) &&
          !player.GetFreeResourcesExtracted(3), "explicit player grants and owner-resolved city wildcard");
}

} // namespace

int main() {
    try {
        city_state();
        local_counts();
        harvest_effects();
        extraction();
        caps();
        imports();
        amenities();
        grants();
        immediate_grants();
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
