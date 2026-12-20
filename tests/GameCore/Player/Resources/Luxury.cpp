#include "GameCore/City/Growth.hpp"
#include "PlotRows.hpp"
#include "GameCore/Definition/Building_XP2.hpp"
#include "GameCore/Map/Plot/Yields.hpp"
#include "PlayerAmountEffectFixture.hpp"
#include "GameCore/Player/Resources/Luxury.hpp"
#include "GameCore/Player/Resources.hpp"

#include <algorithm>
#include <array>
#include <initializer_list>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>

namespace {

using namespace Simulation;
using enum ResourceOwnership;
constexpr Economic standard{100};

GameCore::Definition::Resource resource(const char* type, int happiness, std::optional<int> peak = {}) {
    GameCore::Definition::Resource row{};
    row.SetResourceClassType(type);
    row.SetHappiness(happiness);
    row.peak_chronology = peak;
    return row;
}

constexpr auto luxury_class = "RESOURCECLASS_LUXURY";
constexpr auto bonus_class = "RESOURCECLASS_BONUS";

void Check(bool condition, const char* message) {
    if (!condition) throw std::runtime_error(message);
}

void CheckOrder(const GameCore::Player::Resources& player, std::initializer_list<CityResource> expected) {
    Check(std::ranges::equal(player.Assignments(), expected), "ordered city/resource pairs");
}

void CheckQueries() {
    GameCore::Definition::Resource definitions[]{resource(luxury_class, 6, 4), resource(luxury_class, 4), resource(bonus_class, 0)};
    const auto& peak = definitions[0];
    Check(peak.GetHappinessInEra(4) == 6 && peak.GetHappinessInEra(3) == 4 &&
        peak.GetHappinessInEra(5) == 4 && peak.GetHappinessInEra(0) == 2, "era distance and floor");
    Check(peak.GetHappinessInEra(std::nullopt) == 6 && definitions[1].GetHappinessInEra(8) == 4,
        "unknown era or peak");
    Check(resource(bonus_class, -1, 4).GetHappinessInEra(4) == 0, "no minimum for nonpositive base");

    GameCore::Player::Resources player{definitions};
    auto stock = player.Stock();
    stock[0] = {{2, 1, 5}, 3, -1, 1};
    stock[1] = {{3}, -1, 1, -1};
    stock[2] = {{1}};
    Check(player.GetReservedResourceAmount(0) == 3 && player.GetReservedResourceAmount(1) == -1,
        "raw reservations");
    Check(player.GetResourceAmount(0, Owned) == -1 && player.GetResourceAmount(0, Owned, false) == 2 &&
        player.GetResourceAmount(0, Imported) == 1 && player.GetResourceAmount(0, Exported) == 5 &&
        player.GetResourceAmount(1, Owned) == 3, "only positive reservations reduce owned amounts");
    Check(player.GetAvailableResourceAmount(0) == 0 && player.GetAvailableResourceAmount(0, false) == 3,
        "available excludes third channel");
    Check(!player.HasResource(0, Owned) && player.HasResource(0, Imported) &&
        player.CanAccessResourceForAmenities(0), "access checks channels separately");
    Check(player.IsBannedResource(1) && !player.CanAccessResourceForAmenities(1) &&
        !player.IsBannedResource(0) && player.IsNoCapResource(0) && !player.IsNoCapResource(1),
        "positive ban and cap counters");
    Check(player.GetNumOwnedLuxuries() == 1, "banned owned type counts once, imports and bonuses excluded");
    definitions[1].SetResourceClassType(bonus_class);
    Check(!player.GetNumOwnedLuxuries(), "stockpile observes resource class changes");
    Check(!player.CanAccessResourceForAmenities(-1) && !player.IsBannedResource(3) &&
        !player.IsNoCapResource(-1) && player.GetReservedResourceAmount(3) == 0 &&
        player.GetResourceAmount(0, static_cast<ResourceOwnership>(3)) == 0 &&
        player.GetAvailableResourceAmount(3) == 0, "invalid indices");
}

void CheckCaptures() {
    std::array<GameCore::Definition::Resource, 52> definitions{};
    for (int type : {13, 30, 50}) definitions[type] = resource(luxury_class, 4);
    GameCore::Player::Resources player{definitions};
    const GameCore::Definition::Building_XP2 palace[]{{.entertainment = 2, .present = true}};
    LuxuryCity cities[]{{65536, 1, {palace}}, {131073, 1}};
    auto stock = player.Stock();
    stock[13].amounts[0] = 1;
    player.AllocateLuxuries(std::span{cities}.first(1), standard);
    CheckOrder(player, {{65536, 13}});  // Cotton
    stock[13] = {};
    stock[50].amounts[0] = 1;  // Olives
    for (int tobacco : {0, 1, 1}) {
        stock[30].amounts[0] = tobacco;
        player.AllocateLuxuries(cities, standard);
        for (auto& city : cities) {
            const auto count = player.GetLuxuries(city.id);
            city.sources.amenities.assigned_luxuries = count;
            Check(count == 1 + tobacco &&
                GameCore::City::Growth::GetAmenitiesFromLuxuries(city.sources.amenities) == count &&
                GameCore::City::Growth::GetAmenities(city.sources, standard) == count + (city.id == 65536 ? 2 : 0),
                "Plantation city totals");
        }
    }
    CheckOrder(player, {{131073, 30}, {65536, 30}, {131073, 50}, {65536, 50}});
    Check(player.GetLuxuries(1) == 0, "match whole city ID");
    player.AllocateLuxuries({}, standard);
    CheckOrder(player, {});
}

void CheckRanking() {
    Check(Luxury::LowerSurplus({90, -1}, {1, 0}) && !Luxury::LowerSurplus({1, 0}, {90, -1}) &&
        !Luxury::LowerSurplus({1, -1}, {90, -1}), "ascending signed surplus, no ID tiebreak");
    Check(Luxury::MorePoints({2, 4, false}, {1, 1, true}) &&
        !Luxury::MorePoints({1, 1, true}, {2, 4, false}) &&
        !Luxury::MorePoints({1, 4, true}, {2, 4, false}), "descending points, no type or repeat tiebreak");
    const GameCore::Definition::Resource definitions[]{resource(luxury_class, 1), resource(luxury_class, 2), resource(luxury_class, 1)};
    GameCore::Player::Resources player{definitions};
    for (auto& stock : player.Stock()) stock.amounts[0] = 3;
    LuxuryCity cities[]{{90, 1}, {80, 3}, {10, 2}, {1, 1}};
    auto& sources = cities[1].sources.amenities;
    sources.assigned_luxuries = 4;
    sources.add_per_adjacent_luxury = true;
    sources.adjacent_luxury_plots = 3;
    cities[3].sources.amenities.war_weariness = 1;
    player.AllocateLuxuries(cities, standard);
    // 80 and 1 catch up. Ties keep that ordering, then 80 drops to the back.
    CheckOrder(player, {{80, 1}, {1, 1}, {80, 0}, {1, 2}});
    Check(sources.assigned_luxuries == 4, "borrowed sources unchanged");
    for (auto& stock : player.Stock()) stock.bans = 1;
    player.AllocateLuxuries(cities, standard);
    CheckOrder(player, {});
}

void CheckSharedStock() {
    const GameCore::Definition::Resource definitions[]{{}, resource(luxury_class, 4)};
    static const GameCore::Definition::Resource_Consumption iron{true, 0, 2, 50};
    GameCore::Player::Resources player{standard, {iron, std::nullopt}, definitions};
    const LuxuryCity cities[]{{90, 1}};
    ResourceEffects effects{};
    effects.allocate_luxuries = [&] { player.AllocateLuxuries(cities, standard); };
    player.ChangeResourceAmount(1, Owned, 1, effects);
    CheckOrder(player, {{90, 1}});
    player.ChangeReservedResourceAmount(1, 1);
    player.ChangeFreeResourcesExtracted(0, 2);
    player.DoTurnActivate({}, effects);
    CheckOrder(player, {});
    Check(player.Stock()[0].amounts[0] == 2 && player.Stock()[1].reserved == 1,
        "activation and allocation read the same indexed stock");
    player.ChangeResourceAmount(1, Imported, 1, effects);
    CheckOrder(player, {{90, 1}});
    Check(player.GetNumOwnedLuxuries() == 0, "imports supply amenities without restoring ownership");
    try {
        GameCore::Player::Resources mismatched{standard, {iron}, definitions};
        throw std::runtime_error("accepted mismatched resource collections");
    } catch (const std::invalid_argument&) {}
}

void CheckModifiers() {
    const GameCore::Definition::Resource definitions[]{resource(luxury_class, 4, 1), resource(bonus_class, 0), resource(luxury_class, 1)};
    GameCore::Player::Resources player{definitions};
    player.extra_per_owned_luxury = 1;
    player.extra_per_owned_bonus = 2;
    auto stock = player.Stock();
    stock[0] = {{2, 1}, 1, 0, 1};
    stock[1] = {{1}};
    stock[2] = {{0, 2}};
    const LuxuryCity cities[]{{2, 1}, {1, 1}};
    player.AllocateLuxuries(cities, standard, 2);
    // Era-adjusted two times two copies plus one owned extra. Re-rank only after all five.
    CheckOrder(player, {{2, 0}, {1, 0}, {2, 0}, {1, 0}, {2, 0}, {1, 1}, {2, 1}, {1, 2}});
    Check(player.GetLuxuries(2) == 4 && player.GetLuxuries(1) == 4, "repeated types count");
    stock[0].amounts[1] = 0;
    stock[1].amounts[0] = 0;
    player.AllocateLuxuries(cities, standard, 2);
    CheckOrder(player, {{2, 0}, {1, 0}, {2, 2}});  // One copy cannot wrap.
    player.extra_per_owned_luxury = std::numeric_limits<std::int32_t>::max();
    player.AllocateLuxuries(cities, standard);
    CheckOrder(player, {{2, 2}});  // Signed overflow makes the first supply negative.
}

void CheckEvents() {
    const GameCore::Definition::Resource defs[]{resource(luxury_class, 4, 1), resource(bonus_class, 0), PlotRows::resource({.happiness = 99, .present = false})};
    GameCore::Player::Resources stock{defs};
    Simulation::Test::PlayerAmountFixture live{nullptr, &stock};
    auto& player = *live.game.players[0].EditResources();
    LuxuryCity cities[]{{5, 1}, {9, 1}, {3, 1}};
    for (auto& city : cities) {
        city.sources.amenities.resources = &player;
        city.sources.amenities.city_id = city.id;
    }
    std::string trace;
    auto& effects = live.upkeep.resource_effects;
    effects.luxury_cities = cities;
    effects.chronology = 2;
    effects.report_luxuries = [&] { trace += "L" + std::to_string(player.Assignments().size()); };
    effects.amount_changed = [&](auto, auto, auto) { trace += "S"; };
    effects.report_change = [&](auto) { trace += "R"; };
    effects.compute_park_amenities = [&] { trace += "P"; };
    player.Stock()[2].amounts[0] = 1;
    player.AllocateLuxuries(cities, standard, 2, effects);
    Check(trace == "L0" && player.GetNumOwnedLuxuries() == 0, "empty supply reports, null slot ignored");

    player.ChangeResourceAmount(0, Owned, 2, effects);
    player.ChangeFreeResources(1, 1, effects);
    CheckOrder(player, {{5, 0}, {9, 0}});
    Check(trace == "L0L2SRL2SR", "era and allocation report precede signal and stock report");
    player.ChangeExtraAmenitiesPerOwnedLuxuryResource(1);
    player.ChangeExtraAmenitiesPerOwnedBonusResource(1);
    Check(player.GetExtraAmenitiesPerOwnedLuxuryResource() == 1 &&
          player.GetExtraAmenitiesPerOwnedBonusResource() == 1 && trace == "L0L2SRL2SRL3L4",
          "both modifier changes immediately reallocate");
    CheckOrder(player, {{5, 0}, {9, 0}, {3, 0}, {5, 1}});

    trace.clear();
    player.ChangeNoCapResource(0, 1);
    player.ChangeBannedResource(1, 2);
    player.ChangeBannedResource(1, -1);
    player.ChangeBannedResource(-1, 1);
    player.ChangeNoCapResource(3, 1);
    Check(trace.empty() && player.IsNoCapResource(0) && player.IsBannedResource(1) &&
          player.Assignments().size() == 4, "counter changes alone do not reallocate");
    player.DoTurnActivate({}, effects);
    CheckOrder(player, {{5, 0}, {9, 0}, {3, 0}, {5, 0}, {9, 0}});
    Check(trace == "L5P", "activation applies counters and reports before parks");
    player.ChangeBannedResource(1, -3);
    player.ChangeNoCapResource(0, -2);
    Check(player.Stock()[1].bans == -2 && player.Stock()[0].no_cap == -1, "signed counter changes");

    trace.clear();
    effects.uninitializing = true;
    player.ChangeResourceAmount(0, Owned, -2, effects);
    Check(trace == "SR" && player.Assignments().size() == 5, "teardown preserves old assignments");
    player.ChangeExtraAmenitiesPerOwnedLuxuryResource(0);
    Check(trace == "SRL1", "modifier allocation is unconditional");
    CheckOrder(player, {{5, 1}});
    effects.luxury_cities = std::span<const LuxuryCity>{};
    player.ChangeExtraAmenitiesPerOwnedBonusResource(-2);
    Check(trace == "SRL1L0" && player.Assignments().empty(), "empty roster still emits final event");
}

void CheckLiveAssignments() {
    const GameCore::Definition::Resource defs[]{resource(luxury_class, 1)};
    GameCore::Player::Resources player{defs};
    player.Stock()[0].amounts[0] = 1;
    LuxuryCity cities[]{{1, 1}, {2, 1}};
    auto& live = cities[1].sources.amenities;
    live.resources = &player;
    live.city_id = 2;
    player.AllocateLuxuries(std::span{cities}.last(1), standard);
    CheckOrder(player, {{2, 0}});
    player.AllocateLuxuries(cities, Economic{100, false});
    CheckOrder(player, {{1, 0}}); // Old live luxuries must be gone before querying either city.
}

void CheckHeapFallback() {
    std::array<Luxury::CityScore, 33> cities{};
    std::array<Luxury::Supply, 33> supply{};
    for (unsigned i = 0; i < cities.size(); ++i) {
        cities[i] = {i, 0};
        supply[i] = {static_cast<int>(i), static_cast<int>(i % 5), false};
    }
    Luxury::SortCities(cities, 0);
    Luxury::SortSupply(supply, 0);
    Check(cities.front().id == 18 && cities[31].id == 14 && cities.back().id == 30,
          "exhausted partition budget promotes the right child on ties");
    Check(std::ranges::is_sorted(supply, Luxury::MorePoints) && supply.front().points == 4 &&
          supply.back().points == 0, "supply heap sorts by descending points");
    Luxury::SortCities(cities, cities.size());
    Luxury::SortSupply(supply, supply.size());
    Check(cities.front().id == 18 && std::ranges::is_sorted(supply, Luxury::MorePoints),
          "normal partition budget handles equal cities and repeated point values");
}

void CheckLargeTies() {
    const GameCore::Definition::Resource definitions[]{resource(luxury_class, 1)};
    GameCore::Player::Resources player{definitions};
    player.Stock()[0].amounts[0] = 1;
    std::array<LuxuryCity, 42> cities{};
    for (unsigned i = 0; i < cities.size(); ++i) cities[i] = {i, 3};
    cities[0].population = 1;
    player.AllocateLuxuries(std::span{cities}.first(32), standard);
    CheckOrder(player, {{1, 0}});
    player.AllocateLuxuries(std::span{cities}.first(33), standard);
    CheckOrder(player, {{16, 0}});
    player.AllocateLuxuries(cities, standard);
    CheckOrder(player, {{5, 0}});
}

}  // namespace

int main() {
    try {
        CheckQueries();
        CheckCaptures();
        CheckRanking();
        CheckSharedStock();
        CheckModifiers();
        CheckEvents();
        CheckLiveAssignments();
        CheckHeapFallback();
        CheckLargeTies();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
