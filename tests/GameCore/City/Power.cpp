#include "GameCore/Player/Religion.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GovernorEffectFixture.hpp"
#include "GameCore/Cache/City/Power.hpp"
#include "GameCore/City/Power.hpp"

#include "GameCore/City/Yields.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Unit/Activation.hpp"

#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>
#include <vector>

namespace {
using namespace Simulation;
using Int = std::int32_t;
constexpr auto owned = ResourceOwnership::Owned;
constexpr WorkerCityID home{0, 8}, nearby{0, 9}, edge{0, 10}, outside{0, 11};
constexpr PlotCoord site{0, 0}, other{1, 0}, invalid{-9999, 0};
const GameCore::Definition::Resource_Consumption fuel{true, 0, 0, 50};
constexpr Int unit = 256;

void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

GameCore::City::Power demand(Int amount) {
    GameCore::City::Power power;
    power.m_xRequiredPowerTotal.raw = power.m_xRequiredPowerFromModifiers.raw = amount;
    return power;
}

struct Grid {
    Simulation::Map::LiveCityMap map{12, 4, true, false};
    ResourceClimate climate;
    RegionalDistrict district{1};
    GameCore::Player::Resources stock{Economic{100}, {fuel, fuel, std::nullopt, fuel, fuel}};
    GameCore::City::Buildings plant{{{0}, {0}}}, empty;
    GameCore::City::BuildQueue queue, neighbor_queue;
    PowerRules rules;
    GameCore::City::Power local = demand(2 * unit), neighbor = demand(unit), distant = demand(3 * unit), last = demand(unit);
    PowerCity cities[4]{
        {nearby, 11, neighbor, {empty, neighbor_queue, rules}},
        {home, 2, local, {plant, queue, rules}},
        {edge, 10, distant, {empty, queue, rules}},
        {outside, 9, last, {empty, queue, rules}},
    };
    PowerPlant plants[2]{{0, 0, 1}, {1, 1, 1}};
    PowerNetwork network{0, climate, cities, plants, &map};
    ResourceEffects effects{};

    Grid() {
        climate.definitions = {{0, {4, 3}}, {1, {2, 1}}, {2, {6, 1}}, {3, {0, 1}}};
        stock.Stock()[0].amounts[0] = 5;
        network.district = [&](Int plot) {
            check(plot == 0, "district lookup uses the plant location");
            return &district;
        };
    }
};

void sources() {
    check(PowerCity::IsValidID({0, 0}) && !PowerCity::IsValidID({-1, 0}) &&
          !PowerCity::IsValidID({65535, 1}) && !PowerCity::IsValidID({1, UINT32_MAX}), "city ID sentinels");
    GameCore::City::FreePowerSource free{-2, 3, 7, site};
    check(free.amount_q8 == -2 && free.count == 7 && free.Matches(3, site) && !free.Matches(2, site)
          && !free.Matches(3, other), "free source identity");
    GameCore::City::TemporaryPowerSource temporary{-1, 2, home};
    check(temporary.amount_q8 == -1 && temporary.Matches(2, home) && !temporary.Matches(1, home)
          && !temporary.Matches(2, {1, home.id}), "temporary source identity");
    GameCore::City::GeneratedPowerSource generated{7, 1, -3, nearby, other};
    check(generated.amount_q8 == 7 && generated.fuel_q8 == -3 && generated.Matches(1, nearby, other)
          && !generated.Matches(2, nearby, other) && !generated.Matches(1, home, other)
          && !generated.Matches(1, nearby, site), "generated source identity");

    const GameCore::Player::Religion owner{0};
    GameCore::City::Instance city{home, owner};
    auto& power = city.EditPower();
    power.m_xRequiredPowerFromModifiers.raw = 2 * unit;
    int signals = 0;
    city.turn.power_rules.signal = [&](bool) { ++signals; };
    power.ChangeFreePower(GameCore::FixedPoint::FromRaw(0), GameCore::FreePowerSourceTypes(3), site);
    power.ChangeFreePower(GameCore::FixedPoint::FromRaw(-2), GameCore::FreePowerSourceTypes(3), site);
    check(power.free_sources == eastl::vector<GameCore::City::FreePowerSource>{{0, 3, 1, site}}, "new negative entry has count one");
    power.ChangeFreePower(GameCore::FixedPoint::FromRaw(7), GameCore::FreePowerSourceTypes(3), site);
    power.ChangeFreePower(GameCore::FixedPoint::FromRaw(5), GameCore::FreePowerSourceTypes(3), other);
    power.ChangeFreePower(GameCore::FixedPoint::FromRaw(-8), GameCore::FreePowerSourceTypes(3), site);
    check(power.m_xFreePower.raw == 4 && power.free_sources == eastl::vector<GameCore::City::FreePowerSource>{{0, 3, 1, site}, {5, 3, 1, other}},
          "independent free power floors");
    power.ChangeFreePower(GameCore::FixedPoint::FromRaw(-1), GameCore::FreePowerSourceTypes(3), site);
    power.ChangeFreePower(GameCore::FixedPoint::FromRaw(-1), GameCore::FreePowerSourceTypes(3), site);
    check(power.free_sources.front().count == 0 && signals == 6, "count floor, one recalculation per change");

    power.m_xTemporaryPower.raw = 19;
    power.temporary_sources.push_back(temporary);
    power.generated_sources.push_back(generated);
    power.ResetTemporaryPower();
    check(!power.m_xTemporaryPower.raw && power.temporary_sources == eastl::vector<GameCore::City::TemporaryPowerSource>{{0, 2, home}}
          && power.generated_sources == eastl::vector<GameCore::City::GeneratedPowerSource>{{0, 1, 0, nearby, other}}
          && power.m_xFreePower.raw == 2 && power.m_xRequiredPowerTotal.raw == 512 && signals == 6, "reset retains source keys");
    power.InitializeLists();
    check(power.free_sources.empty() && power.free_sources.capacity() >= 5 && power.temporary_sources.empty()
          && power.generated_sources.empty() && power.sources.empty() && power.m_xRequiredPowerTotal.raw == 512
          && power.m_xFreePower.raw == 2, "initialization clears only lists");
}

template<class T, class Matches>
void transfers(const T& row, Matches matches) {
    T copy(row);
    T moved(std::move(copy));
    T assigned, transferred;
    check(&(assigned = moved) == &assigned && &(transferred = std::move(assigned)) == &transferred,
          "source assignment returns destination");
    check(matches(copy) && matches(moved) && matches(assigned) && matches(transferred),
          "source transfers preserve the original fields");
}

void power_snapshot() {
    using Cache = GameCore::Cache::City::Power;
    using Source = GameCore::FreePowerSourceTypes;
    namespace Reflection = GameCore::CityPower::Reflection;
    static_assert(sizeof(Reflection::FreePowerSource1) == 20 && sizeof(Reflection::RequiredPowerSource1) == 12);
    static_assert(sizeof(Reflection::TemporaryPowerSource1) == 16 && sizeof(Reflection::GeneratedPowerSource1) == 32);
    static_assert(offsetof(Reflection::GeneratedPowerSource1, m_kToCity) == 16);
    static_assert(offsetof(Reflection::GeneratedPowerSource1, m_kLocation) == 24);

    Reflection::GeneratedPowerSource1 empty;
    check(!empty.m_xAmount.raw && !empty.m_xSourceConsumed.raw && empty.m_kLocation == PlotCoord::Default()
          && empty.m_kToCity.IsInvalid() && empty.m_kToCity.GetType() == 2, "generated source defaults");
    check(GameCore::City::RequiredPowerSource{} == GameCore::City::RequiredPowerSource{0, -1, -1}, "required source defaults");
    const GameCore::Player::CityID id(static_cast<GameCore::PlayerTypes>(0x10002), 0x80000003u);
    transfers(id, [](const auto& key) { return key.GetBits() == 0x8000000300020002ULL; });

    ResourceClimate climate;
    const GameCore::Player::Religion owner{0};
    GameCore::City::Instance city{home, owner};
    auto& power = city.EditPower();
    power.m_xRequiredPowerFromModifiers.raw = 2 * unit;
    const PowerCity target{home, 2, power, {city.buildings, city.queue, city.turn.power_rules}};
    const PowerNetwork network{0, climate, {&target, 1}};
    const auto& context = target.context;
    const ProjectPower projects[]{{3, 2, true}};
    city.turn.power_rules.projects = projects;
    city.queue.entries.push_back({{ProductionKind::project, 3}});
    check(&power.GetFreePowerSources() == &power.free_sources &&
          &power.GetRequiredPowerSources() == &power.sources &&
          &power.GetTemporaryPowerSources() == &power.temporary_sources &&
          &power.GetGeneratedPowerSources() == &power.generated_sources, "live source list identity");
    power.ChangeFreePower(GameCore::FixedPoint::FromRaw(257), GameCore::FreePowerSourceTypes(3), site);
    power.ChangeFreePower(GameCore::FixedPoint::FromRaw(15), GameCore::FreePowerSourceTypes(4), site);
    power.ChangeFreePower(GameCore::FixedPoint::FromRaw(2), GameCore::FreePowerSourceTypes(3), invalid);
    check(power.GetFreePowerAtPlot(site) == 0, "unmodified free power has no plot credit");
    power.ChangeModifiedFreePower(-1, context);
    check(power.GetFreePowerAtPlot(site) == 0, "negative modifier has no plot credit");
    power.ChangeModifiedFreePower(51, context);
    check(!power.GetFreePowerAtPlot({site.x + 1, site.y}) &&
          !power.GetFreePowerAtPlot({site.x, site.y + 1}), "both coordinate components must match");
    check(power.GetFreePowerAtPlot(site) == 385 && power.GetFreePowerAtPlot(other) == 0 &&
          power.GetFreePowerAtPlot(invalid) == 3, "first coordinate match and truncated Q8 scale");

    power.ChangeTemporaryPower(7, 1, 3, home, site, target, network);
    power.ChangeGeneratedPower(5, 1, 2, nearby, site);
    power.ChangeGeneratedPower(8, 2, 4, nearby, site);
    power.ChangeGeneratedPower(6, 2, 4, nearby, invalid);
    power.ChangeGeneratedPower(1, 2, -2, nearby, other);
    auto gameplay = []<class T>(const T& source) {
        transfers(source, [&](const T& actual) { return actual == source; });
    };
    gameplay(power.GetFreePowerSources().front());
    gameplay(power.GetTemporaryPowerSources().front());
    gameplay(power.GetRequiredPowerSources().front());

    Cache cache(nullptr);
    cache.Initialize(&power, false, context);
    check(cache.GetFreePower().raw == 411 && cache.GetTemporaryPower().raw == 7 &&
          cache.GetRequiredPower().raw == 1024 && cache.GetMissingPower().raw == 606 &&
          cache.IsFullyPowered() && cache.IsFullyPoweredByActiveProject(), "project overrides shortage");
    check(cache.CountFreePowerBySource(static_cast<Source>(3)).raw == 259 &&
          cache.CountFreePowerBySource(static_cast<Source>(-1)).raw == 0, "raw unmodified source totals");
    Cache::FreePowerSourceFixedList free;
    Cache::GeneratedPowerSourceFixedList generated;
    check(cache.CountFreePowerByPlots(free) == 1, "group free by valid location");
    transfers(free.front(), [](const auto& row) {
        return row.m_xAmount.raw == 272 && row.m_iNumUniqueSources == 2 &&
               row.m_kLocation == site && static_cast<int>(row.m_eSource) == 3;
    });
    check(cache.CountGeneratedPowerByPlots(generated) == 3 && generated[1].m_xAmount.raw == 8 &&
          generated[2].m_kLocation == other && generated[2].m_xSourceConsumed.raw == -2,
          "group by valid location and fuel across recipients, overflowing inline capacity");
    transfers(generated.front(), [](const auto& row) {
        return row.m_xAmount.raw == 12 && row.m_xSourceConsumed.raw == 5 && row.m_kLocation == site &&
               row.m_kToCity.GetBits() == 0x800020000ULL && static_cast<int>(row.m_eSource) == 1;
    });
    transfers(cache.GetTemporaryPowerSources().front(), [](const auto& row) {
        return row.m_xAmount.raw == 7 && static_cast<int>(row.m_eSource) == 1 &&
               row.m_kFromCity.GetBits() == 0x800020000ULL;
    });
    transfers(cache.GetRequiredPowerSources().front(), [](const auto& row) {
        return row.m_xAmount.raw == 512 && static_cast<int>(row.m_eBuildingSource) == -1 &&
               static_cast<int>(row.m_eProjectSource) == 3;
    });

    Cache::Values before, saved;
    Cache::Fill(&power, before, context);
    saved = before;
    power.ResetTemporaryPower();
    power.ChangeFreePower(GameCore::FixedPoint::FromRaw(-257), GameCore::FreePowerSourceTypes(3), site);
    city.queue.entries.clear();
    power.RecalculatePower(context);
    check(power.GetFreePowerAtPlot(site) == 0, "zero row still wins the live plot search");
    Cache::Fill(&power, before, context);
    check(saved.m_kVariants.m_bFullyPoweredByActiveProject && saved.m_kVariants.m_xFreePower.raw == 411 &&
          saved.m_vFreePowerSources.size() == 3 && saved.m_vRequiredPowerSources.size() == 2 &&
          saved.m_vTemporaryPowerSources.size() == 1 && saved.m_vGeneratedPowerSources.size() == 5 &&
          cache.GetGeneratedPowerSources().size() == 5, "snapshots own independent lists");
    cache.Update(&power, false, true, context);
    check(!cache.IsFullyPoweredByActiveProject() && !cache.IsFullyPowered() &&
          cache.GetGeneratedPowerSources().empty() && cache.GetTemporaryPowerSources().empty() &&
          cache.CountGeneratedPowerByPlots(generated) == 0 && generated.empty() &&
          cache.CountFreePowerByPlots(free) == 1 && free.front().m_xAmount.raw == 15 &&
          power.GetGeneratedPowerSources().size() == 5, "refresh filters depleted rows without erasing live keys");
}

void generation() {
    Grid grid;
    auto& power = grid.local;
    power.ChangeGeneratedPower(0, 2, unit, home, site);
    power.ChangeGeneratedPower(1, 2, unit, {-1, 4}, site);
    power.ChangeGeneratedPower(1, 2, unit, {1, UINT32_MAX}, site);
    check(power.generated_sources.empty(), "generation rejects zero and invalid components");
    power.ChangeGeneratedPower(-3, 2, -5, home, invalid);
    check(power.generated_sources == eastl::vector<GameCore::City::GeneratedPowerSource>{{0, 2, -5, home, invalid}},
          "only temporary power checks coordinates, new fuel is signed");
    power.ChangeGeneratedPower(31, 2, 1, home, invalid);
    power.ChangeGeneratedPower(-1, 2, 3, home, invalid);
    power.ChangeGeneratedPower(1, 2, 4, home, site);
    power.ChangeGeneratedPower(2, 2, 6, nearby, site);
    power.ChangeGeneratedPower(3, 1, 9, nearby, site);
    check(power.generated_sources == eastl::vector<GameCore::City::GeneratedPowerSource>{
              {30, 2, 3, home, invalid}, {1, 2, 4, home, site}, {2, 2, 6, nearby, site}, {3, 1, 9, nearby, site}},
          "generated power groups by resource, recipient and plant");
    power.ChangeGeneratedPower(std::numeric_limits<Int>::max(), 2, -5, home, site);
    check(power.generated_sources[1] == GameCore::City::GeneratedPowerSource{0, 2, 0, home, site}, "wrap before independent clamps");
}

void temporary() {
    Grid grid;
    auto& power = grid.neighbor;
    const auto& target = grid.cities[0];
    std::string order;
    grid.rules.signal = [&](bool first) {
        if (order.empty()) {
            check(first && grid.local.generated_sources == eastl::vector<GameCore::City::GeneratedPowerSource>{{3, 0, unit, nearby, site}},
                  "generator updated before recalculation");
        }
        order += 'R';
    };
    grid.network.signal = [&](WorkerCityID id, Int resource) {
        check(power.ever_powered && id == nearby && resource == 0, "temporary signal payload");
        order += 'S';
    };
    auto change = [&](Int delta, WorkerCityID id, PlotCoord plot) {
        power.ChangeTemporaryPower(delta, 0, unit, id, plot, target, grid.network);
    };
    change(1, home, invalid);
    change(1, {-1, 0}, site);
    change(1, {0, UINT32_MAX}, site);
    change(0, home, site);
    check(!power.m_xTemporaryPower.raw && order.empty() && power.temporary_sources.empty(), "temporary guards");
    change(3, home, site);
    change(7, home, other);
    change(-8, home, site);
    change(5, {0, 88}, site);
    change(-10, {0, 89}, site);
    check(order == "RSRSRSRSRS" && !power.m_xTemporaryPower.raw && power.temporary_sources ==
          eastl::vector<GameCore::City::TemporaryPowerSource>{{2, 0, home}, {5, 0, {0, 88}}, {0, 0, {0, 89}}},
          "temporary totals ignore plant plot and survive a missing generator");
    check(grid.local.generated_sources == eastl::vector<GameCore::City::GeneratedPowerSource>{
              {0, 0, 512, nearby, site}, {7, 0, 256, nearby, other}}, "generation records keep separate plants");
}

void notifications() {
    Grid grid;
    auto& target = grid.cities[1];
    auto& power = target.power;
    power.m_xFreePower.raw = 129;
    power.m_xTemporaryPower.raw = 127;
    int sends = 0;
    grid.network.notify = [&](WorkerCityID id, Int required, Int supplied) {
        check(id == home && required == 2 && supplied == 1 &&
              power.last_notification_turn == *grid.network.turn, "notification records turn before delivery");
        ++sends;
    };
    power.CheckNotifications(target, grid.network);
    for (Int turn : {9, 10, 11, 19, 20}) {
        grid.network.turn = turn;
        power.CheckNotifications(target, grid.network);
    }
    grid.network.turn = 30;
    power.m_xTemporaryPower.raw = 512;
    power.CheckNotifications(target, grid.network);
    check(sends == 2 && power.last_notification_turn == 20, "ten-turn interval, missing game, powered city");
}

void fuel_order() {
    Grid grid;
    auto& stock = grid.stock;
    stock.ChangePowerResourceDemandPerTurn(0, 2);
    stock.ChangePowerResourceDemandPerTurn(0, -3);
    stock.ChangePowerResourceDemandPerTurn(-1, 1);
    check(stock.GetPowerResourceDemandPerTurn(0) == -256 && stock.GetPowerResourceDemandPerTurn(-1) == 0,
          "whole demand changes and signed Q8 getter");
    stock.ChangePowerResourceDemandPerTurn(0, 8388608);
    check(stock.GetPowerResourceDemandPerTurn(0) == 2147483392, "demand wraps");
    const PowerFuel a{0, 4}, b{1, 4};
    stock.Stock()[1].amounts[0] = 7;
    check(stock.PreferPowerFuel(a, {1, 3}) && stock.PreferPowerFuel(b, a), "base output before stock");
    stock.ChangeReservedResourceAmount(1, 3);
    check(stock.PreferPowerFuel(a, b), "unreserved owned stock");
    stock.ChangeReservedResourceAmount(1, -1);
    stock.ChangeAccumulatedResourcesPerTurn(0, 1);
    check(stock.PreferPowerFuel(a, b), "accumulation breaks stock tie");
    stock.ChangeAccumulatedResourcesPerTurn(1, 1);
    check(stock.PreferPowerFuel(b, a) && !stock.PreferPowerFuel(a, b) && !stock.PreferPowerFuel(a, a),
          "descending resource index is the last key");
}

void conversion() {
    using ConvertResourceResults = GameCore::Player::Resources::ConvertResourceResults;
    ConvertResourceResults prior, next;
    next.iNumResourcesConverted = -3;
    next.xTotalPowerGenerated.raw = -733;
    next.xPowerRemainder.raw = 255;
    const auto expected = next;
    check(&(prior = std::move(next)) == &prior && prior == expected && next == expected,
          "assignment copies both signed Q8 words without rescaling");
    const ConvertResourceResults zero;
    check(!zero.iNumResourcesConverted && !zero.xTotalPowerGenerated.raw && !zero.xPowerRemainder.raw, "conversion result defaults");
    Grid grid;
    auto& stock = grid.stock;
    auto& power = grid.neighbor;
    auto convert = [&](Int id, Int surplus) {
        return stock.ConvertAvailableResourceToPowerCity(grid.cities[0], grid.cities[1], site, id, surplus,
                                                         grid.network, grid.effects);
    };
    grid.effects.amount_changed = [](Int, auto, Int) { throw std::runtime_error("unexpected resource change"); };
    for (Int id : {-1, 2, 3, 4, 5}) {
        const auto r = convert(id, 14);
        check(!r.iNumResourcesConverted && !r.xTotalPowerGenerated.raw && r.xPowerRemainder.raw == 14 && !power.m_xTemporaryPower.raw,
              "bad resource, missing consumption, no output or no climate join");
    }
    const ProjectPower projects[]{{1, 0, true}};
    grid.rules.projects = projects;
    grid.neighbor_queue.entries.push_back({{ProductionKind::project, 1}});
    check(convert(0, 20).xPowerRemainder.raw == 20 && !power.m_xTemporaryPower.raw, "powered project skips even free surplus");
    grid.neighbor_queue.entries.clear();
    auto r = convert(0, 267);
    check(!r.iNumResourcesConverted && !r.xTotalPowerGenerated.raw && r.xPowerRemainder.raw == 11 && power.m_xTemporaryPower.raw == unit
          && grid.local.generated_sources[0].fuel_q8 == 0, "carry alone supplies city");
    check(convert(0, 40).xPowerRemainder.raw == 40, "fully powered city preserves carry");

    power = demand(5 * unit);
    grid.local.ResetTemporaryPower();
    stock.ChangeReservedResourceAmount(0, 4);
    std::string order;
    grid.network.signal = [&](WorkerCityID id, Int) {
        check(id == nearby, "signal target");
        order += 'P';
    };
    grid.effects.amount_changed = [&](Int resource, auto kind, Int delta) {
        check(resource == 0 && kind == owned && delta == -1 && stock.GetResourceAmount(0, owned) == 0
              && stock.GetPowerResourceDemandPerTurn(0) == 256 && grid.climate.consumed.empty(),
              "demand before debit before climate");
        order += 'D';
    };
    grid.climate.report = [&](Int player, Int resource, Int amount) {
        check(player == 0 && resource == 0 && amount == 1, "climate conversion payload");
        order += 'C';
    };
    r = convert(0, 123);
    check(r.iNumResourcesConverted == 1 && r.xTotalPowerGenerated.raw == 1024 && !r.xPowerRemainder.raw && power.GetMissingPower() == 133
          && order == "PDCP" && stock.GetResourceAccumulationPerTurn(0) == 0
          && grid.local.generated_sources[0] == GameCore::City::GeneratedPowerSource{1147, 0, 256, nearby, site},
          "partial stock, carry and paid supply accumulate in the same record");
    check(grid.climate.co2_by_usage[0] == 12 && grid.climate.co2_by_usage[3] == 0, "usage zero");
    grid.effects.amount_changed = [&](Int, auto, Int delta) {
        check(delta == 0, "zero stock has zero debit");
        order += 'Z';
    };
    check(convert(0, 0) == zero && order == "PDCPZ", "empty stock still dispatches the debit");
    stock.ChangeReservedResourceAmount(0, -4);
    power = demand(3);
    check(convert(0, 0) == zero && order == "PDCPZZ" && power.GetMissingPower() == 3,
          "division truncates below one Q8 step before the ceiling");
    grid.effects.amount_changed = {};
    power = demand(4 * unit + 1);
    r = convert(0, -5);
    check(r.iNumResourcesConverted == 1 && power.GetMissingPower() == 1 && !r.xPowerRemainder.raw,
          "negative carry discarded and truncated quotient leaves a fractional deficit");
    power = demand(4);
    r = convert(0, 0);
    check(r.iNumResourcesConverted == 1 && r.xPowerRemainder.raw == 1020 && power.m_xTemporaryPower.raw == 4, "Q8 ceiling boundary");
}

void changed_demand() {
    Grid grid;
    grid.neighbor = demand(128);
    auto& target = grid.cities[0];
    auto convert = [&](Int surplus) {
        return grid.stock.ConvertAvailableResourceToPowerCity(target, grid.cities[1], site, 0, surplus,
                                                               grid.network, grid.effects);
    };
    grid.network.signal = [&](WorkerCityID, Int) {
        if (grid.neighbor.m_xTemporaryPower.raw == 128) grid.neighbor.m_xRequiredPowerTotal.raw = 4 * unit + 128;
    };
    grid.effects.amount_changed = [&](Int, auto, Int delta) {
        check(delta == -1, "demand sampled again after carry is applied");
        grid.neighbor.m_xRequiredPowerTotal.raw = unit;
    };
    auto result = convert(128);
    check(result.iNumResourcesConverted == 1 && result.xTotalPowerGenerated.raw == 4 * unit && result.xPowerRemainder.raw == 896
          && grid.neighbor.m_xTemporaryPower.raw == unit, "delivery rechecks shortage after stock callbacks");
    grid.neighbor = demand(unit);
    grid.stock.ChangeReservedResourceAmount(0, 5);
    grid.effects.amount_changed = {};
    result = convert(0);
    check(result.iNumResourcesConverted == -1 && result.xTotalPowerGenerated.raw == -4 * unit && !result.xPowerRemainder.raw
          && grid.stock.GetResourceAmount(0, owned, false) == 5 && !grid.neighbor.m_xTemporaryPower.raw
          && grid.climate.consumed[0].amount_q8 == unit, "direct conversion preserves signed over-reservation");
}

void governor() {
    Grid grid;
    GameCore::Player::CulturalIdentity player{0};
    Identity::Context world;
    Governors::Rules rules;
    GameCore::Player::Governors manager{player, world, rules};
    auto& governor = *manager.Add();
    governor.owner = 0;
    governor.assigned = nearby;
    grid.network.governors = &manager;

    Test::GovernorEffectFixture effects(manager, governor);
    using PowerEffect = GameEffects::Effects::AdjustChangeResourcePowerProvidedGovernor;
    auto negative = effects.Create<PowerEffect>("-0.00390625");
    auto zero = effects.Create<PowerEffect>(nullptr);
    check(negative->Apply(effects.subject, 2) && zero->Apply(effects.subject, 3) &&
          governor.GetResourcePowerProvidedChange() == -1 && negative->Remove(effects.subject, 2) &&
          zero->Remove(effects.subject, 3), "signed Q8 floor and missing Amount");
    auto effect = effects.Create<PowerEffect>("1.99609375");
    governor.ChangeResourcePowerProvidedChange(-1);
    check(governor.GetResourcePowerProvidedChange() == -1 && effect->Apply(effects.subject, 4)
          && !governor.GetResourcePowerProvidedChange() && effect->Remove(effects.subject, 4)
          && governor.GetResourcePowerProvidedChange() == -1, "governor modifier applies and removes");
    governor.ChangeResourcePowerProvidedChange(1);
    City city{1, 0};
    GameCore::City::CulturalIdentity local{city, 0, {11, 0}};
    Governors::Site assignment{nearby.id, local};
    rules.governors.resize(1);
    rules.modifiers.push_back({0, effect});
    governor.type = 0;
    governor.promotions = {1};
    manager.OnGovernorEstablished(governor, assignment);
    grid.neighbor = demand(5 * unit);
    const auto convert = [&] {
        return grid.stock.ConvertAvailableResourceToPowerCity(grid.cities[0], grid.cities[1], site, 0, 0, grid.network);
    };
    auto result = convert();
    check(result.iNumResourcesConverted == 1 && result.xTotalPowerGenerated.raw == 5 * unit && grid.climate.co2_by_usage[0] == 12,
          "recipient governor bonus changes generated power, climate uses base output");
    governor.assigned = home;
    grid.neighbor.ResetTemporaryPower();
    result = convert();
    check(result.iNumResourcesConverted == 2 && result.xTotalPowerGenerated.raw == 8 * unit, "generator governor does not help recipient");
    governor.assigned = nearby;
    manager.OnGovernorRemovedFromCity(governor, assignment);
    check(!governor.GetResourcePowerProvidedChange(), "modifier detached");
    governor.ChangeResourcePowerProvidedChange(-4);
    grid.neighbor.ResetTemporaryPower();
    bool rejected = false;
    try {
        (void)convert();
    } catch (const std::domain_error&) {
        rejected = true;
    }
    check(rejected && grid.stock.GetResourceAmount(0, owned) == 2, "malformed zero adjusted rate");
}

void regional() {
    Grid grid;
    auto& network = grid.network;
    std::string trace;
    grid.effects.begin_change_block = [&] { trace += '['; };
    grid.effects.end_change_block = [&] { trace += ']'; };
    grid.effects.amount_changed = [&](Int, auto, Int delta) {
        check(delta == -1, "one fuel per conversion");
        trace += 'D';
    };
    grid.district.range = 0;
    network.signal = [&](WorkerCityID id, Int) {
        if (id == home) grid.district.range = 1;
        trace += id == home ? 'H' : id == nearby ? 'N' : 'E';
    };
    network.visible = [](PlotCoord coord) { return coord == site; };
    network.report = [&](WorkerCityID key, PlotCoord plot, Int resource, Int used, Int delivered) {
        check(key == home && plot == site && !resource && used == 2 && delivered == 6,
              "visible report subtracts final unused surplus");
        trace += 'R';
    };
    network.report_resource = [&](Int id) {
        check(id == 0, "first sorted fuel");
        trace += 'F';
    };
    network.turn = 10;
    network.notify = [&](WorkerCityID id, Int, Int) {
        check(id == outside, "only the out of range city lacks power");
        trace += '!';
    };
    grid.stock.SupplementCityPowerWithResources(network, grid.effects);
    check(trace == "[DHNEDER]F!", "generator first, carry, new debit, report, notification");
    check(grid.local.generated_sources == eastl::vector<GameCore::City::GeneratedPowerSource>{
              {512, 0, 256, home, site}, {256, 0, 0, nearby, site}, {768, 0, 256, edge, site}}
          && !grid.last.m_xTemporaryPower.raw, "wrapped distance from plant includes extended boundary");
    trace.clear();
    network.visible = [](PlotCoord) { return false; };
    grid.stock.SupplementCityPowerWithResources(network, grid.effects);
    check(trace == "[DHNEDE]F" && grid.stock.GetPowerResourceDemandPerTurn(0) == 1024
          && grid.local.generated_sources.size() == 3 && grid.local.generated_sources[0].amount_q8 == 512,
          "standalone supplement resets sources, keeps demand and suppresses invisible reports");
}

void filters() {
    Grid grid;
    auto& network = grid.network;
    std::string events;
    grid.effects.begin_change_block = [&] { events += '['; };
    grid.effects.end_change_block = [&] { events += ']'; };
    network.report_resource = [&](Int id) { events += char('0' + id); };
    auto pass = [&] {
        events.clear();
        grid.stock.SupplementCityPowerWithResources(network, grid.effects);
    };
    for (auto& city : grid.cities) {
        city.power.m_xTemporaryPower.raw = 90;
        city.power.m_xFreePower.raw = city.power.m_xRequiredPowerTotal.raw;
    }
    pass();
    check(events.empty() && !grid.local.m_xTemporaryPower.raw && !grid.last.m_xTemporaryPower.raw, "all powered early return after reset");
    grid.last.m_xFreePower.raw = 0;
    grid.stock.ChangeReservedResourceAmount(0, 5);
    grid.stock.Stock()[0].amounts[1] = 3;
    for (int id : {2, 3, 4}) grid.stock.Stock()[id].amounts[0] = 3;
    pass();
    check(events == "[]", "no valid owned fuel still opens the change block");
    grid.stock.ChangeReservedResourceAmount(0, -5);
    grid.local.m_xFreePower.raw = 0;
    grid.plant.entries[0].pillaged = true;
    pass();
    check(events == "[]0" && !grid.local.m_xTemporaryPower.raw, "eligible fuel is reported even without a usable building");
    grid.plant.entries[0].pillaged = false;
    network.map = nullptr;
    pass();
    check(!grid.local.m_xTemporaryPower.raw, "missing map");
    network.map = &grid.map;
    grid.plant.SetBuildingLocation(0, 77);
    pass();
    check(!grid.local.m_xTemporaryPower.raw, "missing plot");
    grid.plant.SetBuildingLocation(0, 0);
    network.district = [](Int) { return nullptr; };
    pass();
    check(!grid.local.m_xTemporaryPower.raw, "missing district");
    grid.district.range = 10;
    network.district = [&](Int) { return &grid.district; };
    grid.plants[0].regional_range = 0;
    pass();
    check(grid.local.m_xTemporaryPower.raw == 512 && !grid.last.m_xTemporaryPower.raw, "zero base range excludes regional conversion");
    grid.plants[0].regional_range = 1;
    grid.climate.definitions[1].power = 6;
    grid.last = demand(6 * unit);
    grid.stock.Stock()[1].amounts[0] = 1;
    pass();
    check(events == "[]1" && grid.last.m_xTemporaryPower.raw == 6 * unit && grid.local.temporary_sources.back().resource == 1
          && grid.stock.GetResourceAmount(0, owned) == 3 && !grid.stock.GetResourceAmount(1, owned),
          "higher output precedes building order, then fall back to second fuel after depletion");
}

void maintenance() {
    Grid grid;
    auto& stock = grid.stock;
    const BuildingResourceCost costs[]{{0, 2, true}};
    stock.ChangePowerResourceDemandPerTurn(0, 7);
    stock.ChangePowerResourceDemandPerTurn(1, 4);
    stock.Stock()[0].amounts[0] = 3;
    std::vector<Int> demand_at_debit;
    grid.effects.amount_changed = [&](Int, auto, Int) {
        demand_at_debit.push_back(stock.GetPowerResourceDemandPerTurn(0));
    };
    stock.DoTurnResourceMaintenance(costs, grid.effects, &grid.network);
    check(demand_at_debit == std::vector<Int>{0, 256, 256} && !stock.GetPowerResourceDemandPerTurn(1)
          && stock.GetResourceAccumulationPerTurn(0) == -512 && !stock.GetResourceAmount(0, owned),
          "reset all demand, pay building, burn fuel, try exhausted stock");
    check(grid.climate.consumed.size() == 1 && grid.climate.consumed.front().amount_q8 == 768
          && grid.climate.co2_by_usage[0] == 36 && grid.distant.GetMissingPower() == 512,
          "building maintenance and power share the same climate and stock");
    stock.Stock()[0].amounts[0] = 2;
    int overridden = 0;
    grid.effects.consume_for_building = [&](Int, Int amount) { overridden += amount; };
    stock.DoTurnResourceMaintenance(costs, grid.effects, &grid.network);
    check(overridden == 2 && !stock.GetPowerResourceDemandPerTurn(0) && grid.climate.co2_by_usage[0] == 36
          && !grid.local.m_xTemporaryPower.raw && grid.local.generated_sources[0].fuel_q8 == 0,
          "explicit building consumption hook takes precedence, no stale generation");
    stock.ChangePowerResourceDemandPerTurn(0, 1);
    stock.DoTurnResourceMaintenance({});
    check(!stock.GetPowerResourceDemandPerTurn(0), "unbound network still resets demand");
}
}  // namespace

int main() {
    try {
        sources();
        power_snapshot();
        generation();
        temporary();
        notifications();
        fuel_order();
        conversion();
        changed_demand();
        governor();
        regional();
        filters();
        maintenance();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
