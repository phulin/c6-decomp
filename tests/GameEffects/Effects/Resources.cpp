#include "GameCore/Map/Plot/Yields.hpp"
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

struct Fixture : Test::CityProductionFixture {
    Fixture() {
        defs.resources = {{400, bonus, "bonus"}, {401, strategic, "strategic"}, {402, luxury, "luxury"},
                          {403, py::artifact_class, "artifact"}, {404, 99, "other"}};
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
    GameEffects::Effects::AdjustCityExtraAccumulateSpecificResource specific;
    GameEffects::Effects::AdjustExtraAccumaltionTerrainModifier terrain;
    check(common->Apply(f.subject, 0) &&
          diversity->Apply(f.subject, 0) &&
          specific.Initialize({.amount_q8 = 768, .resource_type = 1}) && specific.Apply(c) &&
          terrain.Initialize({.amount_q8 = 50 * 256, .terrain_type = 2}) && terrain.Apply(c),
          "install general, diversity, specific and terrain amounts");
    const GameCore::Definition::Resource defs[]{{}, {}, {}, {.present = false}, {}};
    GameCore::Player::Resources player{Economic{100}, {std::nullopt, mine, GameCore::Definition::Resource_Consumption{false, 0, 2, 5}, mine, mine}, defs};
    GameEffects::Effects::AdjustPlayerResourceAccumulationModifier all, one;
    check(all.Initialize({.amount_q8 = 256}) && all.Apply(player) &&
          !player.GetExtraAccumulationModifier(0) && player.GetExtraAccumulationModifier(1) == 1 &&
          !player.GetExtraAccumulationModifier(2) && !player.GetExtraAccumulationModifier(3) &&
          player.GetExtraAccumulationModifier(4) == 1, "all filters null, missing and nonaccumulating rows");
    check(one.Initialize({.amount_q8 = 512, .resource_type = 2}) && one.Apply(player) &&
          player.GetExtraAccumulationModifier(2) == 2 && one.Remove(player) &&
          !player.GetExtraAccumulationModifier(2), "specific row bypasses accumulation filter");
    ResourcePlot deposit{.visible_resource = 1, .compatible_improvement = true, .specific_bonus = 100};
    const ResourceCity view{.purchased_plots = {&deposit, 1}, .live = &c.GetResources()};
    deposit.terrain = ResourceTerrain{2, &view};
    player.DoTurnActivate({&view, 1});
    check(player.GetResourceAccumulationPerTurn(1) == 14 * 256, "ceil of (2 + 1 + 1 + 3 + 2) times 1.5");
    tile.pillaged = true;
    player.DoTurnActivate({&view, 1});
    check(player.GetResourceAccumulationPerTurn(1) == 11 * 256, "second activation uses updated diversity");
    check(all.Remove(player) && common->Remove(f.subject, 0) && specific.Remove(c) && terrain.Remove(c) &&
          diversity->Remove(f.subject, 0) && !view.GetExtraAccumulationForStrategicDiversityModifier() &&
          !player.GetExtraAccumulationModifier(4), "undo all modifiers");
    player.DoTurnActivate({&view, 1});
    check(player.GetResourceAccumulationPerTurn(1) == 512 && player.GetAvailableResourceAmount(1) == 27,
          "unchanged view sees removal on next activation");
}

void caps() {
    const GameCore::Definition::Resource defs[]{{}, {}, {}, {.present = false}, {}};
    GameCore::Player::Resources player{Economic{67}, {mine, GameCore::Definition::Resource_Consumption{false, 0, 0, 10},
        GameCore::Definition::Resource_Consumption{true, 0, 0, 0}, mine, std::nullopt}, defs};
    ResourceEffects events{};
    std::vector<std::array<Id, 3>> reports;
    events.report_change = [&](Id type) {
        reports.push_back({type, player.GetResourceStockpileCap(0), player.GetResourceStockpileCap(1)});
    };
    GameEffects::Effects::AdjustPlayerResourceStockpileCap cap;
    check(cap.Initialize({.amount_q8 = 255}) && !cap.Apply(player, events) && !cap.Remove(player, events),
          "zero amount rejects both paths");
    for (Id type : {2, 3, 4}) {
        check(cap.Initialize({.amount_q8 = 512, .resource_type = type}) &&
              cap.Apply(player, events) && cap.Remove(player, events), "unavailable cap succeeds without reporting");
    }
    check(reports.empty() && !player.GetResourceStockpileCap(2), "empty and zero caps unchanged");
    check(cap.Initialize({.amount_q8 = 5 * 256}) && cap.Apply(player, events) && cap.Remove(player, events) &&
          cap.Initialize({.amount_q8 = 5 * 256, .resource_type = 1}) &&
          cap.Apply(player, events) && cap.Remove(player, events), "all and specific modifiers");
    check(reports == std::vector<std::array<Id, 3>>{{-1, 36, 9}, {-1, 32, 5}, {1, 32, 8}, {1, 32, 4}},
          "one post-update report per effect, each signed change scales separately");
    GameCore::Player::Resources empty{Economic{100}, {}};
    check(cap.Initialize({.amount_q8 = 256}) && cap.Apply(empty, events) && reports.size() == 5 &&
          reports.back()[0] == -1, "empty all-resources path still reports");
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
    GameEffects::Effects::AdjustPlayerFreeResourceImport imported;
    check(imported.Initialize({.amount_q8 = 767, .resource_type = 1}) && imported.Apply(owner) &&
          player.GetAvailableResourceAmount(1) == 2 && imported.Remove(owner) &&
          !player.GetAvailableResourceAmount(1) && starts == 1, "import changes available luxury immediately");
    GameEffects::Effects::AdjustPlayerFreeResourceImportExtraction rate;
    check(rate.Initialize({.amount_q8 = 513, .resource_type = 0}) && rate.Apply(player) &&
          player.GetResourceImportedExtracted(0) == 2 && !player.GetAvailableResourceAmount(0), "deferred extraction");
    player.DoTurnActivate({});
    check(rate.Remove(player) && !player.GetResourceImportedExtracted(0) && player.GetAvailableResourceAmount(0) == 2,
          "rate reversal preserves extracted stock");
    Test::PlayerAmountFixture live{nullptr, &player};
    Simulation::Test::CheckBoolean<GameEffects::Effects::AdjustPlayerFullAccessOneStrategic>(
        live, live.recipient, "Access", false, [&] { return player.IsFullAccessOneStrategic(); });
}

void amenities() {
    const GameCore::Definition::Resource defs[]{{.class_name = "RESOURCECLASS_LUXURY", .happiness = 2}, {.class_name = "RESOURCECLASS_BONUS"}};
    GameCore::Player::Resources player{defs};
    player.ChangeResourceAmount(0, ResourceOwnership::Owned, 1);
    GameEffects::Effects::AdjustPlayerBanResource ban;
    GameEffects::Effects::AdjustPlayerNoCapResource no_cap;
    check(ban.Initialize({.resource_type = 0}) && ban.Apply(player) && !player.CanAccessResourceForAmenities(0) &&
          no_cap.Initialize({.resource_type = 1}) && no_cap.Apply(player) && player.IsNoCapResource(1) &&
          ban.Remove(player) && player.CanAccessResourceForAmenities(0) && no_cap.Remove(player) &&
          !player.IsNoCapResource(1), "independent ban and allocation cap counters");
    Simulation::Test::PlayerAmountFixture live{nullptr, &player};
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
    GameCore::Player::Resources account{Economic{100}, {std::nullopt, mine, std::nullopt, std::nullopt, std::nullopt}};
    GameCore::Player::Resources next{Economic{100}, {std::nullopt}};
    f.builder.players[0].stock = &account;
    f.builder.players[1].stock = &next;
    std::vector<Id> changes;
    f.builder.players[0].effects.amount_changed = [&](Id id, ResourceOwnership kind, Id delta) {
        check(kind == ResourceOwnership::Owned, "grant goes to owned stock");
        changes.insert(changes.end(), {id, delta});
    };
    GameEffects::Effects::GrantFreeResourceInCity city;
    check(city.Initialize({}) && city.resource == -1 && city.Apply(f.city, f.builder) &&
          city.Remove(f.city, f.builder) && changes.empty(), "missing resource ignored");
    check(city.Initialize({.amount_q8 = 511, .resource_type = 0}) && city.Apply(f.city, f.builder) &&
          account.Stock()[0].amounts[0] == 1, "immediate grant");
    f.city.key.owner = 1;
    check(city.Remove(f.city, f.builder) && next.Stock()[0].amounts[0] == -1 &&
          account.Stock()[0].amounts[0] == 1, "remove resolves current owner");

    GameCore::Unit::Instance unit{0, 0, 65536};
    GameEffects::Effects::GrantFreeResourceFromUnitPlot deposit;
    unit.operations.location = Initialization::invalid;
    check(deposit.Initialize({.amount_q8 = -257}) && deposit.amount == -2 &&
          !deposit.Apply(unit, f.builder), "unplaced unit");
    unit.operations.location = f.p->location;
    f.plot.resource = 1;
    f.plot.owner = 1;
    f.viewer.unlocked[1] = false;
    check(deposit.Initialize({.amount_q8 = 767}) && !deposit.Apply(unit, f.builder) &&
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
    GameEffects::Effects::GrantFreeResourceVisibility visibility;
    check(visibility.Initialize({}) && !visibility.Apply(resources) && !calls &&
          visibility.Initialize({.resource_type = 1}) && !visibility.Apply(resources) &&
          !visibility.Apply(resources) && calls == 1 && !visibility.Remove() &&
          !visibility.SupportsRemove() && f.viewer.unlocked[1], "one permanent unlock");
    check(!deposit.Apply(unit, f.builder) && !deposit.Remove() && !deposit.SupportsRemove() &&
          changes == std::vector{0, 1, 1, 2} && account.Stock()[1].amounts[0] == 2 &&
          !account.GetFreeResourcesExtracted(1) && !f.gameplay.calls,
          "visible foreign deposit grants owned stock without improvements, extraction or RNG");
}

void grants() {
    Fixture f;
    GameCore::Player::Resources player{Economic{100}, {mine, std::nullopt, GameCore::Definition::Resource_Consumption{false, 0, 1, 3}, mine}};
    GameEffects::Effects::GrantPlayerFreeResourceExtracted all;
    GameEffects::Effects::GrantFreeResourceExtracted city;
    std::vector<Id> owners;
    auto resolve = [&](Id owner) -> GameCore::Player::Resources& { owners.push_back(owner); return player; };
    check(all.Initialize({.amount_q8 = 513}) && all.Apply(player) && player.GetFreeResourcesExtracted(0) == 2 &&
          player.GetFreeResourcesExtracted(3) == 2 && !player.GetFreeResourcesExtracted(1) &&
          !player.GetFreeResourcesExtracted(2), "player grant filters by consumption");
    check(city.Initialize({.amount_q8 = 256, .resource_type = 0}) && city.Apply(f.city, resolve) &&
          player.GetFreeResourcesExtracted(0) == 3, "city grant stacks on the current owner");
    player.DoTurnActivate({});
    check(city.Remove(f.city, resolve) && all.Remove(player) && !player.GetFreeResourcesExtracted(0) &&
          player.GetAvailableResourceAmount(0) == 3 && player.GetAvailableResourceAmount(3) == 2,
          "both grant reversals preserve stock");
    check(all.Initialize({.amount_q8 = 256, .resource_type = 1}) && all.Apply(player) &&
          player.GetFreeResourcesExtracted(1) == 1 && all.Remove(player) &&
          city.Initialize({.amount_q8 = 256}) && city.Apply(f.city, resolve) &&
          player.GetFreeResourcesExtracted(3) == 1 && city.Remove(f.city, resolve) &&
          owners == std::vector{0, 0, 0, 0}, "explicit player grants and owner-resolved city wildcard");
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

// XP2 test 0x25e9f80 AdjustCityExtraAccumulateSpecificResource::AdjustCityExtraAccumulateSpecificResource

// XP2 test 0x25f1ae0 AdjustExtraAccumaltionTerrainModifier::AdjustExtraAccumaltionTerrainModifier

// XP2 test 0x25fbef0 AdjustPlayerBanResource::AdjustPlayerBanResource

// XP2 test 0x2495700 AdjustPlayerFreeResourceImport::AdjustPlayerFreeResourceImport

// XP2 test 0x25ffad0 AdjustPlayerFreeResourceImportExtraction::AdjustPlayerFreeResourceImportExtraction

// XP2 test 0x2601050 AdjustPlayerNoCapResource::AdjustPlayerNoCapResource

// XP2 test 0x2602b60 AdjustPlayerResourceAccumulationModifier::AdjustPlayerResourceAccumulationModifier

// XP2 test 0x26030c0 AdjustPlayerResourceStockpileCap::AdjustPlayerResourceStockpileCap

// XP2 test 0x261ea60 GrantFreeResourceExtracted::GrantFreeResourceExtracted

// XP2 test 0x24e6590 GrantFreeResourceFromUnitPlot::GrantFreeResourceFromUnitPlot

// XP2 test 0x24e6af0 GrantFreeResourceInCity::GrantFreeResourceInCity

// XP2 test 0x24e7050 GrantFreeResourceVisibility::GrantFreeResourceVisibility

// XP2 test 0x261f520 GrantPlayerFreeResourceExtracted::GrantPlayerFreeResourceExtracted
