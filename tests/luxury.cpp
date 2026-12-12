#include "c6/luxury.hpp"
#include "c6/stockpile.hpp"

#include <algorithm>
#include <array>
#include <initializer_list>
#include <iostream>
#include <limits>
#include <stdexcept>

namespace {

using namespace c6;
using enum ResourceClass;
using enum ResourceOwnership;
constexpr Economic standard{100};

void Check(bool condition, const char* message) {
    if (!condition) throw std::runtime_error(message);
}

void CheckOrder(const PlayerResources& player, std::initializer_list<CityResource> expected) {
    Check(std::ranges::equal(player.Assignments(), expected), "ordered city/resource pairs");
}

void CheckQueries() {
    constexpr ResourceDefinition definitions[]{{Luxury, 6, 4}, {Luxury, 4}, {Bonus, 0}};
    const auto& peak = definitions[0];
    Check(peak.GetHappinessInEra(4) == 6 && peak.GetHappinessInEra(3) == 4 &&
        peak.GetHappinessInEra(5) == 4 && peak.GetHappinessInEra(0) == 2, "era distance and floor");
    Check(peak.GetHappinessInEra(std::nullopt) == 6 && definitions[1].GetHappinessInEra(8) == 4,
        "unknown era or peak");
    Check(ResourceDefinition{Bonus, -1, 4}.GetHappinessInEra(4) == 0, "no minimum for nonpositive base");

    PlayerResources player{definitions};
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
    Check(!player.CanAccessResourceForAmenities(-1) && !player.IsBannedResource(3) &&
        !player.IsNoCapResource(-1) && player.GetReservedResourceAmount(3) == 0 &&
        player.GetResourceAmount(0, static_cast<ResourceOwnership>(3)) == 0 &&
        player.GetAvailableResourceAmount(3) == 0, "invalid indices");
}

void CheckCaptures() {
    std::array<ResourceDefinition, 52> definitions{};
    for (int type : {13, 30, 50}) definitions[type] = {Luxury, 4};
    PlayerResources player{definitions};
    const GrowthBuilding palace[]{{.entertainment = 2, .present = true}};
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
                CityGrowth::GetAmenitiesFromLuxuries(city.sources.amenities) == count &&
                CityGrowth::GetAmenities(city.sources, standard) == count + (city.id == 65536 ? 2 : 0),
                "Plantation city totals");
        }
    }
    CheckOrder(player, {{131073, 30}, {65536, 30}, {131073, 50}, {65536, 50}});
    Check(player.GetLuxuries(1) == 0, "match whole city ID");
    player.AllocateLuxuries({}, standard);
    CheckOrder(player, {});
}

void CheckRanking() {
    Check(luxury::LowerSurplus({90, -1}, {1, 0}) && !luxury::LowerSurplus({1, 0}, {90, -1}) &&
        !luxury::LowerSurplus({1, -1}, {90, -1}), "ascending signed surplus, no ID tiebreak");
    Check(luxury::MorePoints({2, 4, false}, {1, 1, true}) &&
        !luxury::MorePoints({1, 1, true}, {2, 4, false}) &&
        !luxury::MorePoints({1, 4, true}, {2, 4, false}), "descending points, no type or repeat tiebreak");
    constexpr ResourceDefinition definitions[]{{Luxury, 1}, {Luxury, 2}, {Luxury, 1}};
    PlayerResources player{definitions};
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
    cities[0].population = 0;
    try {
        player.AllocateLuxuries(cities, standard);
        throw std::runtime_error("accepted invalid growth input");
    } catch (const std::invalid_argument&) {}
    CheckOrder(player, {{80, 1}, {1, 1}, {80, 0}, {1, 2}});
    cities[0].population = 1;
    for (auto& stock : player.Stock()) stock.bans = 1;
    player.AllocateLuxuries(cities, standard);
    CheckOrder(player, {});
}

void CheckSharedStock() {
    constexpr ResourceDefinition definitions[]{{}, {Luxury, 4}};
    constexpr ResourceConsumption iron{true, 0, 2, 50};
    PlayerResources player{standard, {iron, std::nullopt}, definitions};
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
        PlayerResources mismatched{standard, {iron}, definitions};
        throw std::runtime_error("accepted mismatched resource collections");
    } catch (const std::invalid_argument&) {}
}

void CheckModifiers() {
    constexpr ResourceDefinition definitions[]{{Luxury, 4, 1}, {Bonus, 0}, {Luxury, 1}};
    PlayerResources player{definitions};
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

void CheckLargeTies() {
    constexpr ResourceDefinition definitions[]{{Luxury, 1}};
    PlayerResources player{definitions};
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
        CheckLargeTies();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
