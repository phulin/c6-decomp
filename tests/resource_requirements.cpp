#include "c6/resource_requirements.hpp"
#include "c6/found_city.hpp"
#include "c6/stockpile.hpp"

#include <iostream>
#include <stdexcept>

namespace {
using namespace c6;
using namespace c6::requirements;
using Kind = ResourceOwnership;
using Int = std::int32_t;

void check(bool condition, const char* reason) {
    if (!condition) throw std::runtime_error(reason);
}

struct Fixture {
    Map map{10, 8, true, false};
    plot_yield::Definitions defs{};
    plot_yield::Rules rules{map, defs};
    plot_yield::Player owner;
    initialization::Player a, b;
    PlayerView context{a}, subject{b};
    PlayerSignals signals;
    Parameters params{std::make_shared<Definition>(), std::make_shared<ModifierObject>(0),
                      std::make_shared<ModifierObject>(1)};
    PlayerQueries players{signals,
        [](const Object& o) -> std::optional<Int> {
            if (o) return o->instance_id;
            return std::nullopt;
        },
        [this](Int id) { return id == 0 ? &context : id == 1 ? &subject : nullptr; }};
    PlayerResources first{Economic{100}, {std::nullopt, std::nullopt, std::nullopt}};
    PlayerResources second{Economic{100}, {std::nullopt, std::nullopt, std::nullopt}};
    ResourceQueries q{rules};
    religion::PlayerReligion religion{0};
    found_city::Record record{{0, 9}, religion};
    std::vector<found_city::Plot> plots = std::vector<found_city::Plot>(map.GetPlotCount());
    GrowthPlots area{record, rules, plots};
    Fixture() {
        constexpr std::uint32_t luxury = 0xa9f06a65;
        a.id = 0;
        b.id = 1;
        defs.resources = {{101, 0, "bonus"}, {102, luxury, "luxury"}, {103, luxury, "luxury"}};
        defs.conditions = {plot_yield::Condition{102, true}};
        owner.unlocked = {true, false, true};
        rules.players.slots[0] = {0, &owner};
        record.identity.location = {4, 4};
        rules.cities = {{record.key}};
        q.stock = {{0, &first}, {1, &second}};
        q.cities[0] = std::span{&area, 1};
    }
};

void luxury() {
    Fixture f;
    PlayerHasDesiredLuxury desired(f.players, f.q);
    f.second.ChangeResourceAmount(0, Kind::Owned, 1);
    check(desired.Initialize(f.params) && desired.Test() == NotMet, "ignore non-luxury");
    f.second.ChangeResourceAmount(2, Kind::Imported, 1);
    auto& tile = f.rules.plots.at(f.map.GetPlotIndex(f.record.identity.location));
    tile.owner = 3;
    f.q.constructed.Emit(&tile);
    f.q.destroyed.Emit(nullptr);
    f.q.enacted.Emit(2, 3);
    check(!desired.IsMet() && desired.Test() == Met, "unrelated events ignored");
    tile.owner = 0;
    f.q.constructed.Emit(&tile);
    check(desired.IsMet(), "imported luxury counts");
    f.first.ChangeResourceAmount(2, Kind::Owned, 1);
    tile.owner = 1;
    f.q.destroyed.Emit(&tile);
    check(!desired.IsMet(), "both players have a copy");
    f.first.ChangeReservedResourceAmount(2, 1);
    f.q.pillaged.Emit(&tile);
    check(desired.IsMet(), "context has none available");
    f.first.ChangeReservedResourceAmount(2, 1);
    f.q.repaired.Emit(&tile);
    check(!desired.IsMet(), "negative amount differs from zero");
    f.first.ChangeReservedResourceAmount(2, -1);
    f.q.conquered.Emit(3, &f.record);
    check(desired.IsMet(), "conquest checks plot owner");
    f.second.ChangeReservedResourceAmount(2, 1);
    f.q.enacted.Emit(2, 0);
    check(!desired.IsMet(), "subject has no spare copy");
    f.second.ChangeReservedResourceAmount(2, -1);
    f.q.expired.Emit(1, 3);
    check(desired.IsMet(), "one participant enough to refresh");
    f.second.ChangeResourceAmount(2, Kind::Imported, -1);
    f.q.reneged.Emit(3, 1);
    check(!desired.IsMet(), "lost import");
    f.second.ChangeResourceAmount(1, Kind::Owned, 2);
    desired.OnTradeDealChanged(0, 2);
    check(desired.IsMet(), "another luxury");
    f.first.ChangeResourceAmount(1, Kind::Imported, 1);
    desired.OnLuxuriesChanged(&tile);
    check(!desired.IsMet(), "context already imports the other luxury");
}

void ownership() {
    Fixture f;
    PlayerHasResourceOwned owned(f.players, f.q, 1);
    PlayerHasResourceVisibility visible(f.players, f.q, 1);
    PlayerHasResourceVisibility invalid(f.players, f.q, -1);
    f.first.ChangeResourceAmount(1, Kind::Imported, 2);
    check(owned.Initialize(f.params) && !owned.IsMet() && visible.Initialize(f.params) &&
          !visible.IsMet() && invalid.Initialize(f.params) && !invalid.IsMet(), "owned and visible independent");
    f.owner.unlocked[1] = true;
    f.first.ChangeResourceAmount(1, Kind::Owned, 1);
    f.q.resources.Emit(&f.subject, 1, Kind::Owned, 1);
    f.q.resources.Emit(&f.context, 0, Kind::Owned, 1);
    f.q.visibility.Emit(&f.subject, 1);
    f.q.visibility.Emit(&f.context, 2);
    check(!visible.IsMet() && !owned.IsMet(), "player and type both required");
    f.q.visibility.Emit(&f.context, 1);
    f.q.resources.Emit(&f.context, 1, Kind::Imported, -4);
    check(visible.IsMet() && owned.IsMet(), "events read live state");
    f.first.ChangeReservedResourceAmount(1, 1);
    owned.OnPlayerResourcesChanged(&f.context, 1);
    check(!owned.IsMet(), "reservation consumes owned copy");
    f.owner.unlocked[1] = false;
    visible.OnPlayerResourceVisibilityChanged(&f.context, 1);
    check(!visible.IsMet(), "unlock revoked");
    f.params.context.reset();
    check(visible.Initialize(f.params) && visible.Test() == NotMet &&
          owned.Initialize(f.params) && owned.Test() == NotMet, "no context");
}

void improvements() {
    Fixture f;
    PlayerHasResourceImproved improved(f.players, f.q, 1);
    const auto* p = found_city::CityHexspace::GetPlotFromCityIndex(f.map, f.record, 1);
    auto& tile = f.rules.plots.at(p->index);
    tile.resource = 1;
    tile.improvement = 0;
    auto& plot = f.plots[p->index];
    plot.owner = 0;
    plot.SetWorkingCity(0, 9);
    check(improved.Initialize(f.params) && !improved.IsMet(), "resource hidden");
    f.owner.unlocked[1] = true;
    f.q.resources.Emit(&f.subject, 1, Kind::Owned, 1);
    f.q.resources.Emit(&f.context, 2, Kind::Owned, 1);
    check(!improved.IsMet() && improved.Test() == Met, "event filter");
    f.q.resources.Emit(&f.context, 1, Kind::Exported, 0);
    check(improved.IsMet(), "improved local resource even without stock");
    tile.pillaged = true;
    improved.OnPlayerResourcesChanged(&f.context, 1);
    check(!improved.IsMet(), "pillage");
    tile.pillaged = false;
    tile.improvement = -1;
    check(improved.Test() == NotMet, "no improvement");
    tile.improvement = 0;
    plot.SetWorkingCity(0, 11);
    check(improved.Test() == NotMet, "other working city");
}
} // namespace

int main() try {
    luxury();
    ownership();
    improvements();
    return 0;
} catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
}

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerHasDesiredLuxury
// XP2 test 0x2523750
void test_0x2523750() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2523750";
}
// XP2 test 0x2381640
void test_0x2381640() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2381640";
}
// XP2 test 0x23817b0
void test_0x23817b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23817b0";
}
// XP2 test 0x23811b0
void test_0x23811b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23811b0";
}
// XP2 test 0x23811c0
void test_0x23811c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23811c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerHasResourceImproved
// XP2 test 0x2631460
void test_0x2631460() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2631460";
}
// XP2 test 0x23f31c0
void test_0x23f31c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23f31c0";
}
// XP2 test 0x23f3220
void test_0x23f3220() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23f3220";
}
// XP2 test 0x23f3090
void test_0x23f3090() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23f3090";
}
// XP2 test 0x23f30a0
void test_0x23f30a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23f30a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerHasResourceOwned
// XP2 test 0x25c74d0
void test_0x25c74d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25c74d0";
}
// XP2 test 0x23be530
void test_0x23be530() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23be530";
}
// XP2 test 0x23be590
void test_0x23be590() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23be590";
}
// XP2 test 0x23be400
void test_0x23be400() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23be400";
}
// XP2 test 0x23be410
void test_0x23be410() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23be410";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerHasResourceVisibility
// XP2 test 0x25294d0
void test_0x25294d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25294d0";
}
// XP2 test 0x2385000
void test_0x2385000() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2385000";
}
// XP2 test 0x2385060
void test_0x2385060() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2385060";
}
// XP2 test 0x2384ed0
void test_0x2384ed0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2384ed0";
}
// XP2 test 0x2384ee0
void test_0x2384ee0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2384ee0";
}
#endif // XP2 scaffold
