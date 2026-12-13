#include "terrain_fixture.hpp"
#include "c6/archaeology.hpp"
#include "c6/production_commands.hpp"
#include "c6/world_effects.hpp"

namespace {
using namespace c6::modifiers;

Definition definition(ModifierArguments arguments = {}) {
    auto d = std::make_shared<SimpleModifierDefinition>();
    d->arguments = std::move(arguments);
    return d;
}

struct WorldFixture : Fixture {
    ResourceClimate fuel;
    climate::Manager climate{fuel, &yields};
    relics::Rules rules;
    relics::Culture culture_state{gameplay, rules};
    archaeology::World sites{harvest, culture_state, 1};
    Object world = std::make_shared<ModifierObject>(1);
    Object player = std::make_shared<ModifierObject>(2);
    Object origin = std::make_shared<ModifierObject>(3);
    WorldBindings bindings{b, climate,
        [this](const Object& o) { return o == world ? &sites : nullptr; },
        [this](const Object& o) { return o == player ? &game.players[0] : nullptr; },
        [this](const Object& o) { return o == origin ? &p : nullptr; }};

    WorldFixture() {
        game.players[0].id = 0;
        processor.players[0].valid = true;
    }
};

void mechanics() {
    WorldFixture f;
    TriggerGameMechanic effect(f.bindings);
    check(effect.GetTypeName() == "EFFECT_TRIGGER_GAME_MECHANIC" && !effect.SupportsRemove(), "mechanic type");
    check(effect.Initialize(definition()) && !effect.Apply(f.world), "missing mechanic");
    check(effect.Initialize(definition({{"MechanicName", "generatelandantiquities"}})) &&
          !effect.Apply(f.world) && !f.sites.land_generated, "case sensitive");
    check(effect.Initialize(definition({{"MechanicName", "GenerateLandAntiquities"}})) &&
          !effect.Apply(f.player) && !f.sites.land_generated, "invalid game interface");
    check(effect.Apply(f.world) && f.sites.land_generated && !f.sites.sea_generated, "land only");
    check(!effect.Remove(f.player) && !effect.Remove(f.world) && !effect.GameEffect::Remove(f.sites) &&
          f.sites.land_generated, "one way");
    auto def = definition({{"MechanicName", "GenerateSeaAntiquities"}});
    auto factory = f.bindings.Factory(12, effect.GetTypeName());
    check(factory && factory->type == 12 && factory->validate(def) == 0, "registered mechanic");
    auto bound = factory->create(def, f.player);
    check(bound && bound->apply(f.world, 9) && f.sites.sea_generated && !bound->remove(f.world, 9) &&
          !f.gameplay.calls, "sea generation through factory without site resources");
    check(!f.bindings.Factory(13, "UNKNOWN"), "unregistered");
}

void players() {
    WorldFixture f;
    ExploreEntireMap explore(f.bindings);
    auto& v = f.sight.EditVisibility(0);
    check(explore.GetTypeName() == "EFFECT_EXPLORE_ENTIRE_MAP" && !explore.SupportsRemove() &&
          !explore.Apply(f.world) && !v.GetNumRevealedHexes(), "no player");
    check(!explore.Apply(f.player) && v.GetNumRevealedHexes() == f.map.GetPlotCount() &&
          !v.IsVisible(0u), "exploration returns false despite revealing every plot");
    check(!explore.Remove(f.world) && !explore.Remove(f.player) &&
          !explore.PlayerEffect::Remove(f.game.players[0]) && v.GetNumRevealedHexes() == f.map.GetPlotCount(),
          "revelation persists");
    AddSequesteredCarbon carbon(f.bindings);
    check(carbon.GetTypeName() == "EFFECT_ADD_PLAYER_SEQUESTERED_CARBON" &&
          carbon.Initialize(definition({{"Amount", "-1.25"}})) && !carbon.Apply(f.origin) &&
          f.climate.sequestered.empty(), "no carbon without player");
    check(carbon.Apply(f.player) && !carbon.Remove(f.player) && f.climate.GetPlayerCarbonSequestered(0) == -2,
          "signed arithmetic shift and permanent change");
    f.game.players[0].id = 2;
    check(carbon.Apply(f.player) && f.climate.sequestered.size() == 1, "ignored by climate for non-major");
    f.game.players[0].id = 0;
    check(carbon.Initialize(definition()) && carbon.Apply(f.player) &&
          f.climate.GetPlayerCarbonSequestered(0) == -2, "missing amount zero");
}

void district_charges() {
    WorldFixture f;
    production_commands::World commands{f.build};
    f.bindings.production = &commands;
    auto& player = f.game.players[0];
    auto& owner = commands.players[0];
    owner.district_percent = 5;
    AdjustPlayerUnitDistrictPercent effect(f.bindings);
    check(effect.GetTypeName() == "EFFECT_ADJUST_PLAYER_UNIT_DISTRICT_PERCENT" &&
          effect.Initialize(definition({{"Amount", "-1.25"}})) && effect.Apply(player) &&
          owner.GetUnitModifiedDistrictPercent() == 3 && effect.Remove(player) &&
          owner.GetUnitModifiedDistrictPercent() == 5, "signed district rate");
    check(effect.Initialize(definition()) && effect.Apply(player) && effect.Remove(player) &&
          owner.district_percent == 5, "missing amount resets to zero");
    auto factory = f.bindings.Factory(31, effect.GetTypeName());
    check(factory && factory->type == 31, "district effect registered");
    auto bonus = factory->create(definition({{"Amount", "20"}}), f.world);
    check(bonus && !bonus->apply(f.origin, 1) && bonus->apply(f.player, 1) &&
          bonus->apply(f.player, 2) && owner.district_percent == 45 &&
          bonus->remove(f.player, 1) && owner.district_percent == 25 &&
          !owner.project_percent && !owner.wonder_percent && !f.gameplay.calls, "stacked build charges");
}

void cliffs() {
    WorldFixture f;
    check(GetAdjacentPlotAtDistance({0, 6}, 4, 2, 32, 16, true, false) == PlotCoord{30, 6}, "wrap west");
    for (Id d = 0; d < 6; ++d)
        check(GetAdjacentPlotAtDistance(f.p.location, d, 1, 32, 16, true, false) ==
              f.map.GetAdjacentPlotLocation(f.p.location, d), "axial offset");
    MapRemoveCliffsInDirection effect(f.bindings);
    check(effect.GetTypeName() == "EFFECT_MAP_REMOVE_CLIFFS_IN_DIRECTION" &&
          effect.Initialize(definition()) && effect.Apply(f.world), "missing interface still succeeds");
    f.terrain_at(f.p.index, 15);
    f.terrain_at(f.neighbor(4), 15);
    const auto* west = f.map.GetPlot(30, 6);
    const auto* east = f.map.GetPlot(2, 6);
    // Direction 4 writes the opposite neighbor of the first land plot.
    f.b.SetCliffOnEdge(east, 1, true);
    f.b.SetCliffOnEdge(west, 1, true);
    f.b.SetCliffOnEdge(&f.p, 1, true);
    const auto cliffs_present = [&] {
        return (f.b.edges.at(west->index).cliff_crossings & 2) && (f.b.edges.at(f.p.index).cliff_crossings & 2);
    };
    check(effect.Apply(f.origin) && cliffs_present(), "zero radius");
    check(effect.Initialize(definition({{"Radius", "1.9"}})) && effect.Apply(f.origin) && cliffs_present(),
          "no second bank within truncated radius");
    std::vector<Id> changes;
    f.b.edge_report = [&](Hash, PlotCoord from, Id, PlotCoord) { changes.push_back(f.map.GetPlotIndex(from)); };
    check(effect.Initialize(definition({{"Radius", "2"}})) && effect.Apply(f.origin) &&
          changes == std::vector<Id>{east->index, west->index}, "opposite neighbor then local edge");
    check((f.b.edges.at(f.p.index).cliff_crossings & 2) && !f.b.edges.at(west->index).cliff_crossings &&
          !effect.Remove(f.origin) && effect.Apply(f.origin) && changes.size() == 2, "persistent and idempotent");
}
} // namespace

int main() {
    mechanics();
    players();
    district_charges();
    cliffs();
}

#if 0 // XP2 scaffold
// GameEffects::Effects::AddSequesteredCarbon
// XP2 test 0x24372e0
void test_0x24372e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24372e0";
}
// XP2 test 0x25e23a0
void test_0x25e23a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25e23a0";
}
// XP2 test 0x23ccbe0
void test_0x23ccbe0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23ccbe0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::ExploreEntireMap
// XP2 test 0x2434300
void test_0x2434300() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2434300";
}
// XP2 test 0x24e1440
void test_0x24e1440() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24e1440";
}
// XP2 test 0x2369820
void test_0x2369820() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2369820";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GameEffect
// XP2 test 0x248d020
void test_0x248d020() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x248d020";
}
// XP2 test 0x2434320
void test_0x2434320() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2434320";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::MapRemoveCliffsInDirection
// XP2 test 0x24f4bb0
void test_0x24f4bb0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24f4bb0";
}
// XP2 test 0x2434b40
void test_0x2434b40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2434b40";
}
// XP2 test 0x236f950
void test_0x236f950() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x236f950";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::PlayerEffect
// XP2 test 0x2468a90
void test_0x2468a90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2468a90";
}
// XP2 test 0x2434d00
void test_0x2434d00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2434d00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::TriggerGameMechanic
// XP2 test 0x2434de0
void test_0x2434de0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2434de0";
}
// XP2 test 0x2434e10
void test_0x2434e10() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2434e10";
}
// XP2 test 0x24fb2f0
void test_0x24fb2f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24fb2f0";
}
// XP2 test 0x2371a70
void test_0x2371a70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2371a70";
}
#endif // XP2 scaffold
