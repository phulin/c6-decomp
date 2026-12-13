#include "construction_fixture.hpp"
#include "c6/deals.hpp"
#include "c6/harvest.hpp"
#include "c6/resource_effects.hpp"
#include "c6/resource_reveal.hpp"

#include <iostream>
#include <stdexcept>

namespace {

using namespace c6;
using namespace c6::resource_effects;
namespace py = plot_yield;

constexpr std::uint32_t bonus = 0xa3fcd07b, luxury = 0xa9f06a65, strategic = 0xc163880a;
constexpr ResourceConsumption mine{true, 0, 2, 50};

void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

struct Fixture : test::ConstructionFixture {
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
        const auto* p = found_city::CityHexspace::GetPlotFromCityIndex(map, city, index);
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
          c.trade.resources == &r && c.growth.amenities.area == &*r.area, "live component bindings");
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
    c.growth.amenities.ChangeExtraAmenityModifier(3);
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
    const trade::ModifierCounts counts{f.city.trade, f.city.trade};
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
    AdjustCityExtraAmenityForLuxuryDiversity extra;
    auto& amenities = f.city.growth.amenities;
    check(extra.Initialize({.amount_q8 = 767}) && extra.Apply(f.city) &&
          CityGrowth::GetAmenitiesFromLuxuries(amenities) == 2, "one improved local luxury");
    lux.pillaged = true;
    check(y.GetCalculatedResourceYieldByCount(0) == 8 && y.GetCalculatedYieldByNumberOfResources(0) == 3 &&
          counts.DestinationLuxury() == 2 && !CityGrowth::GetAmenitiesFromLuxuries(amenities),
          "pillage changes improvement queries while trade retains the visible class");
    check(extra.Remove(f.city) && !amenities.GetExtraAmenityModifier(), "remove luxury modifier");
    f.city.identity.location = {0, 0};
    check(!r.CountLocalResources(luxury), "missing clipped plots are skipped");
}

void harvest_effects() {
    Fixture f;
    visibility::Manager sight{f.game};
    harvest::World harvest{f.builder, sight};
    f.world.harvest = &harvest;
    f.techs.definitions.resize(1);
    f.culture.definitions.resize(1);
    f.plot.resource = 0;
    harvest.resources[0] = {{py::food, 20}};
    PlayerResources player{Economic{100}, {std::nullopt}};
    f.builder.players[0].stock = &player;
    player.ChangePreventHarvestResource(-1);
    check(!player.IsPreventHarvestResource(), "a negative restriction permits harvesting");
    AdjustPlayerPreventHarvestResource block, allow;
    check(block.Initialize({.enable = true}) && allow.Initialize({}) && block.Apply(player) &&
          !player.IsPreventHarvestResource() && block.Apply(player) && player.IsPreventHarvestResource() &&
          !harvest.CanPlayerHarvestResource(f.p, 0, true, true) &&
          !f.world.CanPlayerHarvestResource(f.p, 0, true, true), "stacked prohibition before preview");
    check(allow.Apply(player) && harvest.CanPlayerHarvestResource(f.p, 0, true, true) &&
          allow.Remove(player) && player.IsPreventHarvestResource() && block.Remove(player) &&
          !player.IsPreventHarvestResource(), "false Enable subtracts a count and removal restores it");
    AdjustCityResourceHarvestBonus effect;
    check(effect.Initialize({.amount_q8 = 25 * 256 + 1}) && effect.Apply(f.city) &&
          harvest.CalculateHarvestYield(20, 0, *f.p) == 25 && effect.Remove(f.city) &&
          harvest.CalculateHarvestYield(20, 0, *f.p) == 20, "harvest scales from live city amount");
    check(effect.Initialize({.amount_q8 = -1}) && effect.Apply(f.city) &&
          harvest.CalculateHarvestYield(20, 0, *f.p) == 19 && effect.Remove(f.city),
          "negative Q8 fraction rounds down before applying the percentage");
    check(!f.gameplay.GetCallCount() && !f.map_rng.GetCallCount(), "no preview draw");
}

void extraction() {
    Fixture f;
    auto& c = f.city;
    auto& tile = f.place(1, 1, 2);
    AdjustCityExtraAccumulate common;
    AdjustCityExtraAccumulateForStrategicDiversity diversity;
    AdjustCityExtraAccumulateSpecificResource specific;
    AdjustExtraAccumaltionTerrainModifier terrain;
    check(common.Initialize({.amount_q8 = 256}) && common.Apply(c) &&
          diversity.Initialize({.amount_q8 = 512}) && diversity.Apply(c) &&
          specific.Initialize({.amount_q8 = 768, .resource_type = 1}) && specific.Apply(c) &&
          terrain.Initialize({.amount_q8 = 50 * 256, .terrain_type = 2}) && terrain.Apply(c),
          "install general, diversity, specific and terrain amounts");
    const ResourceDefinition defs[]{{}, {}, {}, {.present = false}, {}};
    PlayerResources player{Economic{100}, {std::nullopt, mine, ResourceConsumption{false, 0, 2, 5}, mine, mine}, defs};
    AdjustPlayerResourceAccumulationModifier all, one;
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
    check(all.Remove(player) && common.Remove(c) && specific.Remove(c) && terrain.Remove(c) &&
          diversity.Remove(c) && !view.GetExtraAccumulationForStrategicDiversityModifier() &&
          !player.GetExtraAccumulationModifier(4), "undo all modifiers");
    player.DoTurnActivate({&view, 1});
    check(player.GetResourceAccumulationPerTurn(1) == 512 && player.GetAvailableResourceAmount(1) == 27,
          "unchanged view sees removal on next activation");
}

void caps() {
    constexpr ResourceDefinition defs[]{{}, {}, {}, {.present = false}, {}};
    PlayerResources player{Economic{67}, {mine, ResourceConsumption{false, 0, 0, 10},
        ResourceConsumption{true, 0, 0, 0}, mine, std::nullopt}, defs};
    ResourceEffects events{};
    std::vector<std::array<Id, 3>> reports;
    events.report_change = [&](Id type) {
        reports.push_back({type, player.GetResourceStockpileCap(0), player.GetResourceStockpileCap(1)});
    };
    AdjustPlayerResourceStockpileCap cap;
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
    PlayerResources empty{Economic{100}, {}};
    check(cap.Initialize({.amount_q8 = 256}) && cap.Apply(empty, events) && reports.size() == 5 &&
          reports.back()[0] == -1, "empty all-resources path still reports");
}

void imports() {
    PlayerResources player{Economic{100}, {mine, std::nullopt}};
    Treasury treasury{0};
    TreasuryInputs gold;
    deals::Player owner{treasury, gold, player};
    int starts = 0;
    owner.import_started = [&](Id type, Id amount) {
        check(type == 1 && amount == 2 && !player.HasResource(1, ResourceOwnership::Imported), "signal before import");
        ++starts;
    };
    AdjustPlayerFreeResourceImport imported;
    check(imported.Initialize({.amount_q8 = 767, .resource_type = 1}) && imported.Apply(owner) &&
          player.GetAvailableResourceAmount(1) == 2 && imported.Remove(owner) &&
          !player.GetAvailableResourceAmount(1) && starts == 1, "import changes available luxury immediately");
    AdjustPlayerFreeResourceImportExtraction rate;
    check(rate.Initialize({.amount_q8 = 513, .resource_type = 0}) && rate.Apply(player) &&
          player.GetResourceImportedExtracted(0) == 2 && !player.GetAvailableResourceAmount(0), "deferred extraction");
    player.DoTurnActivate({});
    check(rate.Remove(player) && !player.GetResourceImportedExtracted(0) && player.GetAvailableResourceAmount(0) == 2,
          "rate reversal preserves extracted stock");
    AdjustPlayerFullAccessOneStrategic access;
    check(access.Initialize({.access = true}) && access.Apply(player) && player.IsFullAccessOneStrategic() &&
          access.Remove(player) && !player.IsFullAccessOneStrategic() &&
          access.Initialize({}) && access.Apply(player) && !player.IsFullAccessOneStrategic() &&
          access.Remove(player) && player.IsFullAccessOneStrategic(), "remove sets inverse access");
}

void amenities() {
    constexpr ResourceDefinition defs[]{{ResourceClass::Luxury, 2}, {ResourceClass::Bonus}};
    PlayerResources player{defs};
    player.ChangeResourceAmount(0, ResourceOwnership::Owned, 1);
    AdjustPlayerBanResource ban;
    AdjustPlayerNoCapResource no_cap;
    check(ban.Initialize({.resource_type = 0}) && ban.Apply(player) && !player.CanAccessResourceForAmenities(0) &&
          no_cap.Initialize({.resource_type = 1}) && no_cap.Apply(player) && player.IsNoCapResource(1) &&
          ban.Remove(player) && player.CanAccessResourceForAmenities(0) && no_cap.Remove(player) &&
          !player.IsNoCapResource(1), "independent ban and allocation cap counters");
    AdjustPlayerOwnedLuxuryAmenities a;
    AdjustPlayerOwnedBonusResourceAmenities b;
    ResourceEffects events{};
    std::vector<std::array<Id, 2>> changes;
    events.allocate_luxuries = [&] {
        changes.push_back({player.GetExtraAmenitiesPerOwnedLuxuryResource(), player.GetExtraAmenitiesPerOwnedBonusResource()});
    };
    check(a.Initialize({.amount_q8 = 513}) && b.Initialize({.amount_q8 = -1}) && a.Apply(player, events) &&
          b.Apply(player, events) && a.Remove(player, events) && b.Remove(player, events) &&
          changes == std::vector<std::array<Id, 2>>{{2, 0}, {2, -1}, {0, -1}, {0, 0}},
          "each change is visible to immediate luxury allocation");
}

void immediate_grants() {
    Fixture f;
    PlayerResources account{Economic{100}, {std::nullopt, mine, std::nullopt, std::nullopt, std::nullopt}};
    PlayerResources next{Economic{100}, {std::nullopt}};
    f.builder.players[0].stock = &account;
    f.builder.players[1].stock = &next;
    std::vector<Id> changes;
    f.builder.players[0].effects.amount_changed = [&](Id id, ResourceOwnership kind, Id delta) {
        check(kind == ResourceOwnership::Owned, "grant goes to owned stock");
        changes.insert(changes.end(), {id, delta});
    };
    GrantFreeResourceInCity city;
    check(city.Initialize({}) && city.resource == -1 && city.Apply(f.city, f.builder) &&
          city.Remove(f.city, f.builder) && changes.empty(), "missing resource ignored");
    check(city.Initialize({.amount_q8 = 511, .resource_type = 0}) && city.Apply(f.city, f.builder) &&
          account.Stock()[0].amounts[0] == 1, "immediate grant");
    f.city.key.owner = 1;
    check(city.Remove(f.city, f.builder) && next.Stock()[0].amounts[0] == -1 &&
          account.Stock()[0].amounts[0] == 1, "remove resolves current owner");

    initialization::StartingUnit unit{0, 0, 65536};
    GrantFreeResourceFromUnitPlot deposit;
    unit.operations.location = initialization::invalid;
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
    visibility::Manager sight{f.game};
    sight.Initialize(16, 12, true, false);
    resource_reveal::Builder reveal{f.game, sight, f.yields};
    resource_reveal::Resources resources{reveal, f.builder, 0, f.viewer};
    Id calls = 0;
    resources.unlocked = [&](Id owner, Id id) {
        check(owner == 0 && id == 1 && f.viewer.unlocked[id], "visibility before unlock");
        ++calls;
    };
    GrantFreeResourceVisibility visibility;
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
    PlayerResources player{Economic{100}, {mine, std::nullopt, ResourceConsumption{false, 0, 1, 3}, mine}};
    GrantPlayerFreeResourceExtracted all;
    GrantFreeResourceExtracted city;
    std::vector<Id> owners;
    auto resolve = [&](Id owner) -> PlayerResources& { owners.push_back(owner); return player; };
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

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityExtraAccumulate
// XP2 test 0x24375b0
void test_0x24375b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24375b0";
}
// XP2 test 0x25e94c0
void test_0x25e94c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25e94c0";
}
// XP2 test 0x23ce6f0
void test_0x23ce6f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23ce6f0";
}
// XP2 test 0x23ce700
void test_0x23ce700() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23ce700";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityExtraAccumulateForStrategicDiversity
// XP2 test 0x24375d0
void test_0x24375d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24375d0";
}
// XP2 test 0x25e9a20
void test_0x25e9a20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25e9a20";
}
// XP2 test 0x23ce7d0
void test_0x23ce7d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23ce7d0";
}
// XP2 test 0x23ce7e0
void test_0x23ce7e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23ce7e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityExtraAccumulateSpecificResource
// XP2 test 0x24375f0
void test_0x24375f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24375f0";
}
// XP2 test 0x25e9f80
void test_0x25e9f80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25e9f80";
}
// XP2 test 0x23ce8b0
void test_0x23ce8b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23ce8b0";
}
// XP2 test 0x23ce8c0
void test_0x23ce8c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23ce8c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityExtraAmenityForLuxuryDiversity
// XP2 test 0x2437610
void test_0x2437610() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2437610";
}
// XP2 test 0x25ea4e0
void test_0x25ea4e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25ea4e0";
}
// XP2 test 0x23ce9d0
void test_0x23ce9d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23ce9d0";
}
// XP2 test 0x23ce9e0
void test_0x23ce9e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23ce9e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityResourceHarvestBonus
// XP2 test 0x2435c30
void test_0x2435c30() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2435c30";
}
// XP2 test 0x257ddb0
void test_0x257ddb0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x257ddb0";
}
// XP2 test 0x23a39a0
void test_0x23a39a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a39a0";
}
// XP2 test 0x23a39b0
void test_0x23a39b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a39b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustExtraAccumaltionTerrainModifier
// XP2 test 0x24378d0
void test_0x24378d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24378d0";
}
// XP2 test 0x25f1ae0
void test_0x25f1ae0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25f1ae0";
}
// XP2 test 0x23d01c0
void test_0x23d01c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d01c0";
}
// XP2 test 0x23d01d0
void test_0x23d01d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d01d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerBanResource
// XP2 test 0x2437cc0
void test_0x2437cc0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2437cc0";
}
// XP2 test 0x25fbef0
void test_0x25fbef0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25fbef0";
}
// XP2 test 0x23d2b00
void test_0x23d2b00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d2b00";
}
// XP2 test 0x23d2b10
void test_0x23d2b10() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d2b10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerFreeResourceImport
// XP2 test 0x24320a0
void test_0x24320a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24320a0";
}
// XP2 test 0x2495700
void test_0x2495700() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2495700";
}
// XP2 test 0x234e880
void test_0x234e880() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x234e880";
}
// XP2 test 0x234e890
void test_0x234e890() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x234e890";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerFreeResourceImportExtraction
// XP2 test 0x2437e40
void test_0x2437e40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2437e40";
}
// XP2 test 0x25ffad0
void test_0x25ffad0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25ffad0";
}
// XP2 test 0x23d3a30
void test_0x23d3a30() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d3a30";
}
// XP2 test 0x23d3a40
void test_0x23d3a40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d3a40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerFullAccessOneStrategic
// XP2 test 0x24320c0
void test_0x24320c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24320c0";
}
// XP2 test 0x2495c60
void test_0x2495c60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2495c60";
}
// XP2 test 0x234e9a0
void test_0x234e9a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x234e9a0";
}
// XP2 test 0x234e9b0
void test_0x234e9b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x234e9b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerNoCapResource
// XP2 test 0x2437ec0
void test_0x2437ec0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2437ec0";
}
// XP2 test 0x2601050
void test_0x2601050() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2601050";
}
// XP2 test 0x23d3e20
void test_0x23d3e20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d3e20";
}
// XP2 test 0x23d3e30
void test_0x23d3e30() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d3e30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerOwnedBonusResourceAmenities
// XP2 test 0x2432270
void test_0x2432270() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2432270";
}
// XP2 test 0x2499dc0
void test_0x2499dc0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2499dc0";
}
// XP2 test 0x234f7e0
void test_0x234f7e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x234f7e0";
}
// XP2 test 0x234f7f0
void test_0x234f7f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x234f7f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerOwnedLuxuryAmenities
// XP2 test 0x2432290
void test_0x2432290() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2432290";
}
// XP2 test 0x249a320
void test_0x249a320() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x249a320";
}
// XP2 test 0x234f8c0
void test_0x234f8c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x234f8c0";
}
// XP2 test 0x234f8d0
void test_0x234f8d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x234f8d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerPreventHarvestResource
// XP2 test 0x2437f20
void test_0x2437f20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2437f20";
}
// XP2 test 0x2602070
void test_0x2602070() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2602070";
}
// XP2 test 0x23d4140
void test_0x23d4140() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d4140";
}
// XP2 test 0x23d4150
void test_0x23d4150() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d4150";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerResourceAccumulationModifier
// XP2 test 0x2437f60
void test_0x2437f60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2437f60";
}
// XP2 test 0x2602b60
void test_0x2602b60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2602b60";
}
// XP2 test 0x23d42f0
void test_0x23d42f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d42f0";
}
// XP2 test 0x23d4300
void test_0x23d4300() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d4300";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerResourceStockpileCap
// XP2 test 0x2437f80
void test_0x2437f80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2437f80";
}
// XP2 test 0x26030c0
void test_0x26030c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x26030c0";
}
// XP2 test 0x23d4620
void test_0x23d4620() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d4620";
}
// XP2 test 0x23d4630
void test_0x23d4630() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d4630";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantFreeResourceExtracted
// XP2 test 0x2438b60
void test_0x2438b60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2438b60";
}
// XP2 test 0x261ea60
void test_0x261ea60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x261ea60";
}
// XP2 test 0x23dcb50
void test_0x23dcb50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23dcb50";
}
// XP2 test 0x23dcb60
void test_0x23dcb60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23dcb60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantFreeResourceFromUnitPlot
// XP2 test 0x24344f0
void test_0x24344f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24344f0";
}
// XP2 test 0x24e6590
void test_0x24e6590() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24e6590";
}
// XP2 test 0x236aca0
void test_0x236aca0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x236aca0";
}
// XP2 test 0x236acb0
void test_0x236acb0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x236acb0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantFreeResourceInCity
// XP2 test 0x2434510
void test_0x2434510() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2434510";
}
// XP2 test 0x24e6af0
void test_0x24e6af0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24e6af0";
}
// XP2 test 0x236ade0
void test_0x236ade0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x236ade0";
}
// XP2 test 0x236adf0
void test_0x236adf0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x236adf0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantFreeResourceVisibility
// XP2 test 0x2434530
void test_0x2434530() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2434530";
}
// XP2 test 0x24e7050
void test_0x24e7050() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24e7050";
}
// XP2 test 0x236af20
void test_0x236af20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x236af20";
}
// XP2 test 0x236af30
void test_0x236af30() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x236af30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantPlayerFreeResourceExtracted
// XP2 test 0x2438ba0
void test_0x2438ba0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2438ba0";
}
// XP2 test 0x261f520
void test_0x261f520() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x261f520";
}
// XP2 test 0x23dcef0
void test_0x23dcef0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23dcef0";
}
// XP2 test 0x23dcf00
void test_0x23dcf00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23dcf00";
}
#endif // XP2 scaffold
