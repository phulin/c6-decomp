#include "terrain_fixture.hpp"
#include "c6/components/archaeology.hpp"
#include "c6/components/culture_components.hpp"
#include "c6/components/game_components.hpp"
#include "c6/modifiers/events/external_types.hpp"
#include "c6/production_commands/production_commands.hpp"
#include "c6/modifiers/world_effects.hpp"

namespace {
using namespace c6::modifiers;
namespace ev = c6::modifiers::events;
namespace comp = c6::components;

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
    ev::Objects objects{cities, yields};
    comp::Context component_context;
    comp::Game component_registry{component_context, {}};
    Object invalid = std::make_shared<ModifierObject>(4);
    Object world = ev::MakeGameObject(objects, 0, 0);
    Object player;
    Object origin;
    WorldBindings bindings{b, climate};

    WorldFixture() {
        game.players[0].id = 0;
        processor.players[0].valid = true;
        game.player_to_index[0] = game.player_to_id[0] = 0;
        component_registry.archaeology_index = 0;
        component_registry.live.push_back({init::MakeHash("GameArchaeology"), "GameArchaeology", {},
            comp::GameArchaeologyComponent::CreateComponent(sites)});
        game.components = &component_registry;
        player = objects.MakeObject(&game.players[0]);
        ev::ImprovementReference reference;
        reference.plot = p.index;
        reference.owner = 0;
        origin = ev::MakeObject(objects, reference);
    }
};

void mechanics() {
    WorldFixture f;
    TriggerGameMechanic effect(f.bindings);
    check(effect.GetTypeName() == "EFFECT_TRIGGER_GAME_MECHANIC" && !effect.SupportsRemove(), "mechanic type");
    check(effect.Initialize(definition()) && !effect.Apply(f.invalid), "missing game interface");
    check(effect.Initialize(definition({{"MechanicName", "generatelandantiquities"}})) &&
          !effect.Apply(f.world) && !f.sites.land_generated, "case sensitive");
    check(effect.Initialize(definition({{"MechanicName", "GenerateLandAntiquities"}})) &&
          !effect.Apply(f.invalid) && !f.sites.land_generated, "invalid game interface");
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
          !explore.Apply(f.invalid) && !v.GetNumRevealedHexes(), "no player");
    check(!explore.Apply(f.player) && v.GetNumRevealedHexes() == f.map.GetPlotCount() &&
          !v.IsVisible(0u), "exploration returns false despite revealing every plot");
    check(!explore.Remove(f.world) && !explore.Remove(f.player) &&
          !explore.PlayerEffect::Remove(f.game.players[0]) && v.GetNumRevealedHexes() == f.map.GetPlotCount(),
          "revelation persists");
    AddSequesteredCarbon carbon(f.bindings);
    check(carbon.GetTypeName() == "EFFECT_ADD_PLAYER_SEQUESTERED_CARBON" &&
          carbon.Initialize(definition({{"Amount", "-1.25"}})) && !carbon.Apply(f.invalid) &&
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
    check(bonus && !bonus->apply(f.invalid, 1) && bonus->apply(f.player, 1) &&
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

// XP2 test 0x23ccbe0 AddSequesteredCarbon::GetTypeInfo
// XP2 test 0x24372e0 AddSequesteredCarbon::~AddSequesteredCarbon
// XP2 test 0x25e23a0 AddSequesteredCarbon::AddSequesteredCarbon

// XP2 test 0x2351db0 AdjustPlayerUnitDistrictPercent::GetTypeInfo
// XP2 test 0x24325b0 AdjustPlayerUnitDistrictPercent::~AdjustPlayerUnitDistrictPercent
// XP2 test 0x24a2220 AdjustPlayerUnitDistrictPercent::AdjustPlayerUnitDistrictPercent

// XP2 test 0x2369820 ExploreEntireMap::GetTypeInfo
// XP2 test 0x2434300 ExploreEntireMap::~ExploreEntireMap
// XP2 test 0x24e1440 ExploreEntireMap::ExploreEntireMap

// XP2 test 0x2434320 GameEffect::~GameEffect
// XP2 test 0x248d020 GameEffect::GameEffect

// XP2 test 0x236f950 MapRemoveCliffsInDirection::GetTypeInfo
// XP2 test 0x2434b40 MapRemoveCliffsInDirection::~MapRemoveCliffsInDirection
// XP2 test 0x24f4bb0 MapRemoveCliffsInDirection::MapRemoveCliffsInDirection

// XP2 test 0x2370350 PlayerAdjustYieldFromDelegations::GetTypeInfo
// XP2 test 0x2434c40 PlayerAdjustYieldFromDelegations::~PlayerAdjustYieldFromDelegations
// XP2 test 0x24f7690 PlayerAdjustYieldFromDelegations::PlayerAdjustYieldFromDelegations

// XP2 test 0x2370470 PlayerAdjustYieldFromEmbassies::GetTypeInfo
// XP2 test 0x2434c60 PlayerAdjustYieldFromEmbassies::~PlayerAdjustYieldFromEmbassies
// XP2 test 0x24f7bf0 PlayerAdjustYieldFromEmbassies::PlayerAdjustYieldFromEmbassies

// XP2 test 0x2434d00 PlayerEffect::~PlayerEffect
// XP2 test 0x2468a90 PlayerEffect::PlayerEffect

// XP2 test 0x2371a70 TriggerGameMechanic::GetTypeInfo
// XP2 test 0x2434de0 TriggerGameMechanic::~TriggerGameMechanic
// XP2 test 0x2434e10 TriggerGameMechanic::~TriggerGameMechanic
// XP2 test 0x24fb2f0 TriggerGameMechanic::TriggerGameMechanic
