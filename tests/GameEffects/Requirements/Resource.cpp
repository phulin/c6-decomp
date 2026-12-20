#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Instance.hpp"
#include "PlotRows.hpp"
#include "RequirementFixture.hpp"
#include "GameEffects/Requirements/Resource.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "Simulation/FoundCity/CityHexspace.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Player/Resources.hpp"

#include <iostream>
#include <stdexcept>

namespace {
using namespace Simulation;
using namespace Simulation::Requirements;
using Kind = ResourceOwnership;
using Int = std::int32_t;

void check(bool condition, const char* reason) {
    if (!condition) throw std::runtime_error(reason);
}

struct Fixture {
    Simulation::Map::LiveCityMap map{10, 8, true, false};
    GameCore::AI::ValueManager defs{};
    GameCore::Map::Improvement::Yields rules{map, defs};
    PlotYield::Player owner;
    GameCore::Player::Instance a, b;
    PlayerView context{a}, subject{b};
    PlayerSignals signals;
    Parameters params{std::make_shared<GameEffects::SimpleRequirementDefinition>(), std::make_shared<ModifierObject>(0),
                      std::make_shared<ModifierObject>(1)};
    PlayerQueries players{signals,
        [](const Object& o) -> std::optional<Int> {
            if (o) return o->GetInstanceId();
            return std::nullopt;
        },
        [this](Int id) { return id == 0 ? &context : id == 1 ? &subject : nullptr; }};
    GameCore::Player::Resources first{Economic{100}, {std::nullopt, std::nullopt, std::nullopt}};
    GameCore::Player::Resources second{Economic{100}, {std::nullopt, std::nullopt, std::nullopt}};
    ResourceQueries q{rules};
    GameCore::Player::Religion religion{0};
    GameCore::City::Instance record{{0, 9}, religion};
    std::vector<GameCore::Map::Plot::CityAttributes> plots = std::vector<GameCore::Map::Plot::CityAttributes>(map.GetPlotCount());
    GrowthPlots area{record, rules, plots};
    Fixture() {
        constexpr std::uint32_t luxury = 0xa9f06a65;
        a.id = 0;
        b.id = 1;
        defs.resources = PlotRows::resources({{101, 0, "bonus"}, {102, luxury, "luxury"}, {103, luxury, "luxury"}});
        defs.conditions = {PlotYield::Condition{102, true}};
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
    GameEffects::Requirements::PlayerHasDesiredLuxury desired(f.players, f.q);
    f.second.ChangeResourceAmount(0, Kind::Owned, 1);
    check(desired.Initialize(f.params) && desired.Test() == GameEffects::RequirementState::NotMet, "ignore non-luxury");
    f.second.ChangeResourceAmount(2, Kind::Imported, 1);
    auto& tile = f.rules.plots.at(f.map.GetPlotIndex(f.record.identity.location));
    tile.owner = 3;
    f.q.constructed.Emit(&tile);
    f.q.destroyed.Emit(nullptr);
    f.q.enacted.Emit(2, 3);
    check(!desired.IsMet() && desired.Test() == GameEffects::RequirementState::Met, "unrelated events ignored");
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
    GameEffects::Requirements::PlayerHasResourceOwned owned(f.players, f.q, 1);
    GameEffects::Requirements::PlayerHasResourceVisibility visible(f.players, f.q, 1);
    GameEffects::Requirements::PlayerHasResourceVisibility invalid(f.players, f.q, -1);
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
    check(visible.Initialize(f.params) && visible.Test() == GameEffects::RequirementState::NotMet &&
          owned.Initialize(f.params) && owned.Test() == GameEffects::RequirementState::NotMet, "no context");
}

void improvements() {
    Fixture f;
    GameEffects::Requirements::PlayerHasResourceImproved improved(f.players, f.q, 1);
    const auto* p = FoundCity::CityHexspace::GetPlotFromCityIndex(f.map, f.record, 1);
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
    check(!improved.IsMet() && improved.Test() == GameEffects::RequirementState::Met, "event filter");
    f.q.resources.Emit(&f.context, 1, Kind::Exported, 0);
    check(improved.IsMet(), "improved local resource even without stock");
    tile.pillaged = true;
    improved.OnPlayerResourcesChanged(&f.context, 1);
    check(!improved.IsMet(), "pillage");
    tile.pillaged = false;
    tile.improvement = -1;
    check(improved.Test() == GameEffects::RequirementState::NotMet, "no improvement");
    tile.improvement = 0;
    plot.SetWorkingCity(0, 11);
    check(improved.Test() == GameEffects::RequirementState::NotMet, "other working city");
}

void test_constructors() {
    Fixture f;
    using Simulation::Test::CheckFreshRequirement;
    CheckFreshRequirement(GameEffects::Requirements::PlayerHasDesiredLuxury(f.players, f.q));
    CheckFreshRequirement(GameEffects::Requirements::PlayerHasResourceVisibility(f.players, f.q, 1));
    CheckFreshRequirement(GameEffects::Requirements::PlayerHasResourceOwned(f.players, f.q, 1));
    CheckFreshRequirement(GameEffects::Requirements::PlayerHasResourceImproved(f.players, f.q, 1));
}

} // namespace

int main() try {
    test_constructors();
    luxury();
    ownership();
    improvements();
    return 0;
} catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
}
