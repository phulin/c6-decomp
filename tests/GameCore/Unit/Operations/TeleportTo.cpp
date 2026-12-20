#include "Simulation/PlotYield/DistrictState.hpp"
#include "GameEffects/Instance.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "GameCore/Rules/Movement/Instance.hpp"
#include "Simulation/TurnUnit.hpp"
#include "Simulation/Modifiers/EffectFactory.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameEffects/Effects/UnitTeleport.hpp"
#include "GameEffects/Objects/EffectOwners.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "ConstructionFixture.hpp"

#include <algorithm>
#include <iostream>
#include <stdexcept>

using GameCore::Player::ComponentID;
using GameCore::PlayerTypes;

namespace {
using namespace Simulation;
using namespace Simulation::TeleportOperations;
namespace init = Initialization;
namespace uo = UnitOperations;

constexpr PlotCoord home{6, 6}, away{10, 6}, port{7, 6}, distant{11, 6};
constexpr Hash sea_hash = 0xc8ce5dfb, city_hash = 0x1e5838b9, air_hash = 0xc124d677;

void check(bool condition, const char* what) {
    if (!condition) throw std::runtime_error(what);
}

struct Fixture : Test::ConstructionFixture, ops::Effects {
    init::GrantPlayer& player = grants.State(0);
    Simulation::Movement::Player& roster = player.movement;
    ops::MoveServices moves{roster, *this};
    GameCore::ObjectPairing::Manager pairs;
    ImprovementCapture capture{0, true, map, pairs};
    Rebase air{capture, grants.occupants, grants.layer_zero_counts};
    std::map<Id, UnitEndPlot> end_plots;
    std::map<Hash, TurnUnit> units;
    std::vector<GameCore::Player::ComponentID> keys = std::vector<GameCore::Player::ComponentID>(map.GetPlotCount());
    TrainingDistricts districts{map, keys};
    PlotYield::DistrictState center{0, true};
    TeleportOperations::World state{world, districts};
    uo::Results results;
    uo::Definitions rows{{{city_hash}, {air_hash}, {sea_hash}}};
    Registry registry{rows};
    std::map<Hash, ops::Context> contexts;
    std::map<Hash, GameCore::Unit::Operations::Manager> actors;
    std::map<Hash, GameCore::Pathfinder::ResultNodeArray> caches;
    std::map<Hash, ops::FormationState> groups;
    std::map<Hash, GameCore::Rules::Players::Shared::Instance> placements;
    std::map<Id, Simulation::Movement::Plot> tiles;
    std::vector<const Simulation::Movement::Unit*> occupants;
    std::vector<Hash> validations, moved, order;
    std::vector<ops::Event> events;
    Id status = 1, hidden = -1;
    const Id remote = map.GetPlotIndex(away);
    const Id harbor = map.GetPlotIndex(port);

    Fixture() {
        game.lists.alive = {1, 0};
        gameplay.Initialize(78);
        grants.types.resize(3);
        for (Id i = 0; i < 3; ++i) {
            auto& type = grants.types[i];
            type.domain = i;
            type.hash = 100 + i;
            type.formation_class = 20 + i;
            type.base_moves = 2;
            type.layer = i == 1 ? 1 : 0;
        }
        grants.plot = [](auto&, auto&) {
            init::PlacementPlot plot;
            plot.city_domain_valid = true;
            return plot;
        };
        state.bases = [&](Id owner) -> Rebase& {
            check(owner == 0, "owner of air bases");
            return air;
        };
        state.refresh = [&](auto& actor) { bind(actor); order.push_back(1); };
        state.placement = [&](const GameCore::Unit::Operations::Manager& actor) -> const GameCore::Rules::Players::Shared::Instance& {
            const auto group = actor.unit.formation.value();
            auto& rules = placements.try_emplace(group, map, roster.formations.at(group),
                                                  roster.units, 0, 0).first->second;
            rules.players[0].player = &roster;
            for (Id i = 0; i < 3; ++i) rules.definitions[i].formation_class_hash = 20 + i;
            rules.plot = [&](PlotCoord pos) -> const Simulation::Movement::Plot& {
                return tiles[map.GetPlotIndex(pos)];
            };
            rules.occupants = [&](PlotCoord pos, Id layer) -> Simulation::Movement::Occupants {
                occupants.clear();
                for (auto key : grants.occupants.GetUnits(pos, layer))
                    occupants.push_back(&roster.units.at(key.GetID()));
                return occupants;
            };
            return rules;
        };
        moves.validate = [&](const auto&, PlotCoord, Hash flags, PlotCoord* alt, Id range, auto filter) {
            check(!filter && range == INT32_MAX, "validation arguments");
            if (!alt) validations.push_back(flags);
            return status;
        };
        moves.edge = [&](auto from, auto to) {
            GameCore::Rules::Movement::Instance step{{1,2,2,2}, {16,12,true,false}, {}, {}, {}, false,false,false,{}};
            step.from.location = from;
            step.to.location = to;
            step.to.terrain_cost = 1;
            return step;
        };
        moves.in_zoc = [](auto) { return false; };
        auto& hooks = moves.ordinary;
        hooks.report_move = [&](auto& actor, PlotCoord) {
            const auto dest = actor.operations.location;
            check(actor.formation->location == dest &&
                  grants.occupants.IsUnitAt({PlayerTypes(0), actor.context.unit_id, ComponentID::UNIT}, dest.x, dest.y, actor.unit.layer),
                  "map membership and formation changed before report");
            moved.push_back(actor.context.unit_id);
            order.push_back(2);
        };
        hooks.update_sight = [&](auto&, auto) { order.push_back(3); };
        hooks.improvement_moved = [&](auto&, auto) { order.push_back(4); };
        hooks.fortification_grants = [](auto) { return std::vector{2, -1, 1}; };
        hooks.aftermath = [&](auto& actor, auto, auto) {
            check(actor.operations.fortify_turns == 1, "ordered fortification grants");
            order.push_back(5);
        };
        air.end_plot = [&](Id i) { return &end_plots.try_emplace(i, UnitEndPlot{i}).first->second; };
        air.BindChildren(moves);
        capture.at_war = [](Id other) { return other == 1; };
        registry.Initialize();
        state.Register(registry);
    }

    void bind(GameCore::Unit::Operations::Manager& actor) {
        const auto group = actor.unit.formation.value();
        actor.cache = &caches[group];
        actor.formation = &groups.try_emplace(group, roster.formations.at(group),
            actor.operations.location, [this](Hash id) -> GameCore::Unit::Operations::Manager* {
                const auto it = actors.find(id);
                return it == actors.end() ? nullptr : &it->second;
            }).first->second;
    }

    GameCore::Unit::Operations::Manager& add(Id type, PlotCoord where = home) {
        auto& unit = *grants.InitUnit(0, type, where);
        auto& ctx = contexts[unit.id];
        ctx = {0, unit.id, 0, -1, 1, -1, -1, true, true, true, false, false, true, true, 0, 1};
        ctx.map = &map;
        ctx.visible_to_owner = [&](auto& plot) { return plot.index != hidden; };
        registry.Bind(ctx);
        auto& movement = roster.units.at(unit.id);
        auto& actor = actors.try_emplace(unit.id, movement, unit.operations, nullptr,
                                         ctx, *this, nullptr, &moves).first->second;
        bind(actor);
        auto& turn = units.try_emplace(unit.id, movement, unit.health, unit.operations).first->second;
        turn.location = where;
        turn.plot = air.end_plot(map.GetPlotIndex(where));
        air.units.push_back({turn, &actor});
        return actor;
    }

    GameCore::Unit::Operations::Manager& escort(GameCore::Unit::Operations::Manager& actor) {
        auto& peer = add(2);
        const auto old = *peer.unit.formation;
        cities.RemoveUnit(0, old, peer.context.unit_id);
        cities.DestroyFormation(0, old);
        groups.erase(old);
        peer.unit.formation = actor.unit.formation;
        actor.formation->formation.members.push_back(peer.context.unit_id);
        bind(peer);
        return peer;
    }

    void ocean() {
        for (Id index : {p->index, remote}) {
            yields.plots.at(index).terrain = 1;
            tiles[index].water = true;
        }
    }

    GameCore::Player::ComponentID district(Id index, Id slots = 1) {
        const ComponentID key{PlayerTypes(0), Hash(index), ComponentID::DISTRICT};
        capture.districts.push_back({key, index, slots});
        keys.at(index) = key;
        districts.players[0] = capture.districts;
        return key;
    }

    void centers() {
        plot.district = &center;
        auto& other = yields.plots.at(remote);
        other.owner = 0;
        other.city_id = 42;
        other.district = &center;
        city.identity.location = away;
        district(remote);
        district(harbor);
    }

    ops::Request request(Hash hash, PlotCoord coord = init::invalid) {
        uo::Arguments args;
        if (coord.IsValid()) args = {{uo::Key::x, Hash(coord.x)}, {uo::Key::y, Hash(coord.y)}};
        ops::Request result;
        check(registry.MakeRequest(hash, args, result), "runtime location request");
        return result;
    }

    void Send(Simulation::Movement::Event event) override {
        if (event.type == Simulation::Movement::EventType::unit_exhausted) order.push_back(6);
    }
    void Send(Id, Hash, ops::Event event) override {
        events.push_back(event);
        if (event.type == ops::EventType::started) order.push_back(event.subtype);
        if (event.type == ops::EventType::movement_completed) order.push_back(7);
    }
    std::optional<bool> CanStartOperation(Id, Id, Id) override { return {}; }
    void ProcessPending() override {}
    void UpdateEndTurnBlockingState(Id) override {}
};

struct Bermuda : Fixture {
    init::MinorCivBonuses bonuses;
    GameCore::Unit::Operations::Manager& actor = add(0);
    GameCore::Unit::Instance& unit = player.units.at(actor.context.unit_id);
    Modifiers::Events::Objects objects{cities, yields, {}};
    GameEffects::Instance effects{objects.pool, {.unit_grants = &grants}};
    Modifiers::Object target = objects.MakeObject(&unit);
    GameCore::Unit::Operations::TeleportTo handler{state};
    GameEffects::Effects::UnitTeleport effect;
    Bermuda() {
        game.player_to_index[0] = game.player_to_id[0] = game.players[0].id = 0;
        processor.players[0].valid = true;
        effects.units()->teleport = &handler;
        effects.units()->pairs = &pairs;
        effects.units()->operations = [this](const GameCore::Unit::Instance& u) { return &actors.at(u.id); };
    }
    GameEffects::EffectParameters parameters() {
        return {effects, std::make_shared<Modifiers::DefinitionRef>(def), {}};
    }
    std::shared_ptr<GameEffects::SimpleModifierDefinition> def =
        std::make_shared<GameEffects::SimpleModifierDefinition>();

    void water(PlotCoord pos) {
        const auto index = map.GetPlotIndex(pos);
        yields.plots.at(index).terrain = 1;
        tiles[index].water = true;
    }
};

void teleport_parameters() {
    Bermuda f;
    auto& effect = f.effect;
    GameEffects::TypeInfo info;
    info.CommonName("original");
    GameEffects::Effects::UnitTeleport::GetTypeInfo(info);
    check(std::string_view(GameEffects::Effects::UnitTeleport::GetTypeName()) == "EFFECT_UNIT_TELEPORT" &&
          std::string_view(info.GetCommonName()) == "original" && info.GetArguments().empty(),
          "teleport name and empty type info update");
    check(effect.min_range == 0 && effect.max_range == 9999 && effect.keep_domain, "constructor");
    f.def->arguments = {{"MinRange", "3.75"}, {"MaxRange", "1"}, {"KeepDomain", "0"}};
    check(effect.Initialize(f.parameters()) && effect.min_range == 3 && effect.max_range == 3 &&
          effect.keep_domain, "Q8 floor, reversed bounds and fixed domain flag");
    f.def->arguments = {{"MinRange", "-2"}, {"MaxRange", "-0.25"}};
    check(effect.Initialize(f.parameters()) && !effect.min_range && !effect.max_range, "negative bounds");
    f.def->arguments.clear();
    check(effect.Initialize(f.parameters()) && !effect.min_range && effect.max_range == 9999, "restore defaults");
}

void teleport_gates() {
    Bermuda f;
    auto& a = f.actor;
    check(!f.effect.Apply(&f.unit) && !f.effect.Apply({}, 1), "land and missing subjects");
    f.ocean();
    const auto parent = f.district(f.harbor);
    const auto child = f.air.units.front().GetComponentID();
    f.pairs.AddChild(parent, child);
    check(f.effect.Apply(&f.unit) && a.operations.queue.empty(), "paired child is a successful no-op");
    f.pairs.RemoveChild(parent, child);
    auto& peer = f.escort(a);
    check(f.effect.Apply(&f.player.units.at(peer.context.unit_id)) && peer.operations.queue.empty() &&
          f.validations.empty() && !f.gameplay.calls, "only formation member zero searches");
    f.status = 2;
    check(f.effect.Apply(&f.unit) && f.validations == std::vector<Hash>{0} &&
          a.operations.queue.empty() && !f.gameplay.calls && f.gameplay.seed == 78,
          "all destinations rejected, no random draw");
    f.status = 1;
    check(f.effect.Apply(&f.unit) && a.operations.queue.size() == 1 && f.gameplay.calls == 1 &&
          f.gameplay.seed == 174855535 && a.operations.queue.front().parameters->target == away,
          "single candidate still draws once");
    check(a.Activate() == ops::Result::continued && a.operations.location == away &&
          peer.operations.location == away && a.operations.queue.empty() && f.gameplay.calls == 1,
          "activate queued teleport for the formation without a second draw");
    check(f.effect.Remove(&f.unit) && a.operations.location == away && f.gameplay.calls == 1,
          "removal leaves the unit in place");
}

void teleport_order() {
    Bermuda f;
    f.water(home);
    const std::vector<PlotCoord> expected{{14,0}, {14,1}, {13,0}, {15,0}, {13,1}};
    for (auto pos : expected) f.water(pos);
    f.water({14,2});
    std::vector<PlotCoord> visited;
    f.moves.validate = [&](const auto&, PlotCoord dest, Hash, PlotCoord*, Id, auto) {
        visited.push_back(dest);
        return 1;
    };
    f.def->arguments = {{"MaxRange", "1"}};
    GameEffects::Factories::EffectFactory<GameEffects::Effects::UnitTeleport> factory;
    auto effect = factory.Create(f.parameters());
    f.gameplay.Initialize(3);
    auto& queue = f.actor.operations.queue;
    queue.emplace_back(f.request(city_hash, port));
    check(effect && effect->Apply(f.target, 0) && visited == expected &&
          f.gameplay.seed == 3310558080u && f.gameplay.calls == 1 && !f.map_rng.calls,
          "opposite center, clipped ring order, inclusive maximum and gameplay draw");
    check(queue.size() == 2 && queue.front().parameters->target == port &&
          queue.back().runtime_id == 2 && queue.back().parameters->target == expected[3] &&
          queue.back().push_turn == f.actor.context.turn && f.actor.operations.location == home &&
          f.moved.empty(), "append after existing order without activation");
    check(effect->Remove(f.target, 0) && queue.size() == 2 && f.gameplay.calls == 1,
          "removal does not cancel the order");
}

void teleport_rejection() {
    Bermuda f;
    f.water(home);
    f.water({14, 0});
    f.water({14, 1});
    f.def->arguments = {{"MinRange", "1"}, {"MaxRange", "1"}};
    auto& a = f.actor;
    check(f.effect.Initialize(f.parameters()) && f.effect.Apply(&f.unit) && a.operations.queue.size() == 1 &&
          a.operations.queue.front().parameters->target == PlotCoord{14, 1},
          "positive minimum excludes the opposite center");
    f.yields.plots.at(30).feature = 0;
    check(a.Activate() == ops::Result::rejected_removed && a.operations.queue.empty() &&
          a.operations.location == home && f.gameplay.calls == 1 && f.gameplay.seed == 174855535,
          "revalidate when activating, no redraw for newly blocked target");
    f.yields.plots.at(30).feature = -1;
    Registry missing(f.rows);
    missing.Initialize();
    missing.Bind(f.contexts.at(a.context.unit_id));
    check(f.effect.Apply(&f.unit) && a.operations.queue.empty() && f.gameplay.calls == 2 &&
          f.moved.empty(), "failed request creation does not roll back the draw");
}

void teleport_limit() {
    Bermuda f;
    for (Hash i = 0; i < f.map.GetPlotCount(); ++i) f.water(f.map.GetPlotXY(i));
    GameEffects::Effects::UnitTeleport::Destinations choices{f.handler, f.actor};
    choices(nullptr);
    choices(f.p);
    choices(f.map.GetPlot(away));
    choices(f.map.GetPlot(away));
    check(choices.indices == std::vector<std::uint16_t>{106, 106}, "filter and retain duplicate indices");
    std::vector<PlotCoord> visited;
    f.moves.validate = [&](const auto&, PlotCoord dest, Hash, PlotCoord*, Id, auto) {
        visited.push_back(dest);
        return 1;
    };
    choices.indices.resize(36);
    choices(f.map.GetPlot(port));
    choices(f.map.GetPlot(away));
    check(choices.indices.size() == 37 && choices.indices.back() == f.harbor &&
          visited == std::vector<PlotCoord>{port}, "stop validating after candidate 37");
    visited.clear();
    f.gameplay.Initialize(35);
    check(f.effect.Apply(&f.unit) && visited.size() == 37 && f.gameplay.seed == 4263307552u &&
          f.gameplay.calls == 1 && f.actor.operations.queue.back().parameters->target == visited[36],
          "last candidate is reachable with a bound of 37");
    f.def->arguments = {{"MinRange", "2000"}};
    visited.clear();
    check(f.effect.Initialize(f.parameters()) && f.effect.Apply(&f.unit) &&
          !visited.empty() && visited.front() == PlotCoord{2,8} && f.gameplay.calls == 2,
          "minimum saturates at the half-width, wrapped first point on ring eight");
}

void archived_registry() {
    // linux-operation-registry/native-1.json. Other slots use synthetic hashes.
    Fixture f;
    std::vector<GameCore::Definition::UnitOperation> slots;
    for (Hash i = 0; i < 63; ++i) slots.push_back({0x10000000 + i});
    slots[27].hash = air_hash;
    slots[50].hash = sea_hash;
    slots[51].hash = city_hash;
    const uo::Definitions rows(std::move(slots));
    Registry registry(rows);
    registry.Initialize();
    registry.RegisterAvailable({.teleport = &f.state});
    check(registry.SlotCount() == 63, "archive collection size");
    for (auto [id, hash] : std::map<Id, Hash>{{27, air_hash}, {50, sea_hash}, {51, city_hash}}) {
        const auto* handler = registry.GetHandler(id);
        check(handler && handler->GetHash() == hash && handler->GetType() == id &&
              registry.GetHandlerIDFromHash(hash) == id && registry.GetHandlerFromHash(hash) == handler &&
              dynamic_cast<GameCore::SharedParameters::SingleLocation*>(handler->MakeParameters().get()),
              "archive handler slot, reverse lookup and parameter type");
    }
    check(dynamic_cast<GameCore::Unit::Operations::ReBase*>(registry.GetHandler(27)) &&
          dynamic_cast<GameCore::Unit::Operations::TeleportTo*>(registry.GetHandler(50)) &&
          dynamic_cast<GameCore::Unit::Operations::TeleportToCity*>(registry.GetHandler(51)) &&
          !dynamic_cast<GameCore::Unit::Operations::XP1::TeleportToCity*>(registry.GetHandler(51)),
          "native vtable identities");
}

void registration() {
    Fixture f;
    ops::Context ctx{};
    f.registry.Bind(ctx);
    const auto verify = [&]<class T>(Hash hash, Id id) {
        const T handler(f.state);
        check(T::GetOperationHash() == hash && handler.GetHash() == hash &&
              T::Create(f.state)->GetHash() == hash && T::GetOperationType(ctx) == id,
              "factory, constructor, hash and collection index");
        const auto params = handler.MakeParameters();
        check(dynamic_cast<GameCore::SharedParameters::SingleLocation*>(params.get()) && params->target == init::invalid,
              "fresh single location");
        check(T::Register(f.registry, f.state) &&
              dynamic_cast<const T*>(f.registry.GetHandler(id)), "registration in native slot");
    };
    verify.operator()<GameCore::Unit::Operations::TeleportTo>(sea_hash, 2);
    verify.operator()<GameCore::Unit::Operations::ReBase>(air_hash, 1);
    verify.operator()<GameCore::Unit::Operations::TeleportToCity>(city_hash, 0);
    verify.operator()<GameCore::Unit::Operations::XP1::TeleportToCity>(city_hash, 0);

    ops::Request out;
    out.append = out.from_user = true;
    out.flags = 5;
    out.directive = 8;
    check(GameCore::Unit::Operations::TeleportTo::MakeRequest(f.registry, away, out) && out.runtime_id == 2 &&
          out.parameters->target == away && out.flags == 5 && out.append, "water request");
    const auto first = out.parameters;
    check(GameCore::Unit::Operations::ReBase::MakeRequest(f.registry, home, out) && out.runtime_id == 1 &&
          out.parameters->target == home && out.parameters != first && out.directive == 8 &&
          out.from_user, "rebase request preserves fields");
    f.registry.Uninitialize();
    const auto prior = out;
    check(!GameCore::Unit::Operations::ReBase::MakeRequest(f.registry, away, out) && !GameCore::Unit::Operations::TeleportTo::MakeRequest(f.registry, away, out)
          && prior == out, "missing handlers leave requests untouched");
}

void lookup() {
    Fixture f;
    f.centers();
    auto& tile = f.yields.plots.at(f.remote);
    check(IsCity(tile, f.defs) && !IsCity(f.yields.plots.at(f.harbor), f.defs), "city attributes");
    tile.city_id = 0xfffe002a;
    check(GetOwningCity(tile) == ComponentID{PlayerTypes(0), tile.city_id, ComponentID::CITY} &&
          f.state.GetCity(away) == GetOwningCity(tile), "owning city component");
    const auto& player = f.cities.players.at(0);
    check(FindSlot(player.cities, 42) == &f.city && !FindSlot(player.cities, UINT32_MAX) &&
          !FindSlot(player.cities, 43) && FindCity(player, tile.city_id) == &f.city,
          "city slot ignores serial");
    check(f.state.GetCity(0, tile.city_id) == &f.city && !f.state.GetCity(1, 42) &&
          f.state.GetCityAt(away) == &f.city && !f.state.GetCityAt(port) &&
          !f.state.GetCityAt(init::invalid) && !f.state.GetCity({3, -2}).IsValid(), "city lookup");
    f.yields.players.slots[0].mapping = -1;
    check(!f.state.GetCityAt(away), "invalid player mapping");
    f.yields.players.slots[0].mapping = 0;
    tile.city_id = UINT32_MAX;
    check(!f.state.GetCityAt(away), "invalid city ID");
    tile.feature = -2;
    tile.impassable = true;
    check(GetFeatureType(tile) == -2 && IsImpassable(tile), "signed feature and impassability");
}

void ocean_gates() {
    Fixture f;
    auto& a = f.add(0);
    GameCore::Unit::Operations::TeleportTo handler(f.state);
    const auto req = f.request(sea_hash, away);
    const auto* dest = f.map.GetPlot(away);
    check(!handler.CanUnitEverTeleport(nullptr) && !handler.CanUnitEverTeleport(&a) &&
          !handler.CanStart(a, req, away, true), "land origin");
    f.ocean();
    a.unit.remaining_q8 = 0;
    check(handler.CanUnitEverTeleport(&a) && handler.CanStart(a, {}, {}, true) &&
          !handler.CanStart(a, {}, home, false) && a.CanStart(req), "no move gate on ocean teleport");
    check(!handler.IsValidTeleportDestination(nullptr, dest) &&
          !handler.IsValidTeleportDestination(&a, nullptr) &&
          !handler.IsValidTeleportDestination(&a, f.p), "null or same plot");
    f.contexts.at(a.context.unit_id).has_plot = false;
    check(!handler.CanUnitEverTeleport(&a), "missing current plot");
    f.contexts.at(a.context.unit_id).has_plot = true;
    auto& tile = f.yields.plots.at(f.remote);
    const auto valid = [&] { return handler.IsValidTeleportDestination(&a, dest); };
    f.validations.clear();
    tile.terrain = 0;
    check(!valid(), "land");
    tile.terrain = 1;
    f.tiles[f.remote].terrain_shallow = true;
    check(!valid(), "shallow water");
    f.tiles[f.remote].terrain_shallow = false;
    f.cities.landmass_sizes[4] = f.world.lake_max_size;
    f.cities.plots[f.remote].landmass = 4;
    check(!valid(), "lake at threshold");
    ++f.cities.landmass_sizes[4];
    tile.impassable = true;
    check(!valid(), "impassable");
    tile.impassable = false;
    tile.feature = 0;
    check(!valid() && f.validations.empty(), "features reject before placement");
    tile.feature = -1;
    f.status = 2;
    check(!valid() && f.validations == std::vector<Hash>{0}, "alternate placement rejected");
    f.status = 1;
    auto& other = f.add(0, away);
    check(!valid(), "friendly limit on actor layer");
    a.unit.layer = other.unit.layer + 1;
    check(valid(), "different layer");
    a.operations.location = init::invalid;
    check(!handler.CanStart(a, req, home, true), "invalid actor location");
}

void placement() {
    Fixture f;
    auto& a = f.add(0);
    f.ocean();
    a.operations.SetNeedsMovementCompletion(true);
    check(f.state.SetUnit(a, away, 0, 0) == 1 && a.operations.location == away &&
          !a.operations.GetNeedsMovementCompletion() && f.grants.layer_zero_counts[f.remote] == 1 &&
          f.order == std::vector<Hash>{7, 2, 3, 4, 5}, "direct placement");
    check(f.state.SetUnit(a, home, 8, 0) == 1 && a.operations.location == home &&
          f.capture.plots[f.remote].layer_zero.empty() &&
          f.capture.plots[f.p->index].layer_zero.front() == &f.units.at(a.context.unit_id),
          "group placement keeps occupation current");
    auto& land = f.add(2);
    auto& rules = f.placements.try_emplace(*land.unit.formation, f.map, land.formation->formation,
                                            f.roster.units, 0, 0).first->second;
    rules.unlock_embarkation = true;
    f.order.clear();
    land.operations.needs_movement_completion = true;
    auto& unit = f.player.units.at(land.context.unit_id);
    f.grants.embark_changed = [&](auto& subject, bool embarked, bool deployed) {
        check(&subject == &unit && deployed && subject.health.embarked == embarked &&
              land.unit.embarked == embarked && !land.operations.needs_movement_completion &&
              f.units.at(unit.id).location == subject.operations.location &&
              f.grants.occupants.IsUnitAt({PlayerTypes(0), unit.id, ComponentID::UNIT}, subject.operations.location.x,
                                         subject.operations.location.y, 0),
              "embark listener sees completion, movement, health, turn view and layer");
        f.order.push_back(embarked ? 8 : 9);
    };
    land.unit.modifiers.embarked_base = 0;
    check(f.state.SetUnit(land, away, 0, 0) == 1 && land.unit.embarked &&
          !land.unit.remaining_q8 && !land.formation->formation.remaining_q8 &&
          f.grants.layer_zero_counts[f.remote] == 1 &&
          f.order == std::vector<Hash>{7, 8, 6, 2, 3, 4, 5},
          "zero embarked maximum exhausts moves after embark and before placement report");
    f.order.clear();
    check(f.state.SetUnit(land, port, 8, 0) == 1 && !land.unit.embarked && !land.unit.remaining_q8 &&
          f.capture.plots[f.remote].layer_zero.empty() && f.grants.layer_zero_counts[f.remote] == 0 &&
          f.order == std::vector<Hash>{9, 2, 3, 4, 5}, "teleport disembarks at dry port");
    auto& aircraft = f.add(1);
    f.moves.ordinary.report_move = [&](auto& actor, PlotCoord) {
        check(&actor == &aircraft && actor.formation->location == away &&
              f.player.movement.formations.at(*actor.unit.formation).GetLocation() == away &&
              f.units.at(actor.context.unit_id).plot->index == f.remote,
              "air teleport updates both formations and the turn view before reporting");
        f.order.push_back(2);
    };
    f.order.clear();
    check(f.state.SetUnit(aircraft, away, 8, 0) == 1 && !aircraft.operations.needs_movement_completion &&
          f.order == std::vector<Hash>{2, 3, 4, 5} && !f.gameplay.calls, "air teleport without deferral");
}

void ocean_start() {
    Fixture f;
    auto& a = f.add(0);
    auto& peer = f.escort(a);
    peer.unit.embarked = true;
    auto& child = f.add(1);
    auto& patrol = f.add(1, port);
    patrol.unit.activity = ops::intercept;
    const auto parent = f.air.units[0].GetComponentID();
    f.pairs.AddChild(parent, {PlayerTypes(0), 1, ComponentID::DISTRICT});
    f.pairs.AddChild(parent, {PlayerTypes(0), 999, ComponentID::UNIT});
    f.pairs.AddChild(parent, f.air.units[2].GetComponentID());
    f.pairs.AddChild(parent, f.air.units[3].GetComponentID());
    f.ocean();
    GameCore::Unit::Operations::TeleportTo handler(f.state);
    ops::StartData data;
    handler.Start(a, f.request(sea_hash), data);
    check(f.events.empty(), "invalid destination has no effects");
    std::vector<Hash> flags;
    f.moves.placement = [&](auto&, auto, Hash options, Hash validate) {
        check(!validate, "no validation on Set");
        flags.push_back(options);
        return 2;
    };
    const auto req = f.request(sea_hash, away);
    handler.Start(a, req, data);
    check(flags == std::vector<Hash>{0} && f.events == std::vector<ops::Event>{
          {ops::EventType::started, sea_hash, 0}} && !data.remove && !data.action,
          "started before placement and stop on non-exact placement");
    f.moves.placement = [&](auto& actor, auto dest, Hash options, Hash validate) {
        flags.push_back(options);
        if (&actor == &child) f.pairs.RemoveChild(parent, f.air.units[3].GetComponentID());
        return f.state.SetUnit(actor, dest, options, validate);
    };
    int rebases = 0;
    f.moves.rebase_unit = [&](auto& actor, auto from, auto to, bool notify) {
        check(&actor == &patrol && from == port && to == away && !notify, "intercept child rebase");
        ++rebases;
    };
    a.operations.SetNeedsMovementCompletion(true);
    f.order.clear();
    const auto before = a.unit.remaining_q8;
    a.operations.queue.emplace_back(req);
    a.Start(data);
    check(flags == std::vector<Hash>{0, 0, 8, 8} && rebases == 1 && !data.remove && !data.action &&
          f.moved == std::vector<Hash>{a.context.unit_id, peer.context.unit_id, child.context.unit_id},
          "actor, formation, then snapshot of children");
    check(a.operations.location == away && peer.operations.location == away &&
          child.operations.location == away && a.unit.remaining_q8 == before &&
          f.air.units.front().unit.location == away && f.air.units.front().unit.plot->index == f.remote &&
          f.player.movement.formations.at(*child.unit.formation).GetLocation() == away &&
          f.grants.layer_zero_counts.at(f.remote) == 2 && f.grants.layer_zero_counts.at(f.p->index) == 0,
          "live unit positions, stack counts and moves");
    check(f.order == std::vector<Hash>{sea_hash, 7, 2, 3, 4, 5, 2, 3, 4, 5, 2, 3, 4, 5} &&
          f.gameplay.calls == 0, "ocean effect order and RNG");
}

void city_gates() {
    Fixture f;
    auto& a = f.add(2);
    GameCore::Unit::Operations::TeleportToCity handler(f.state);
    GameCore::Unit::Operations::XP1::TeleportToCity alt(f.state);
    const auto req = f.request(city_hash, away);
    auto& def = f.grants.types.at(2);
    auto& unit = f.player.units.at(a.context.unit_id);
    check(!handler.CanUnitEverTeleport(nullptr) && !handler.CanUnitEverTeleport(&a),
          "ordinary unit");
    def.spy = true;
    check(IsSpy(def) && !handler.CanUnitEverTeleport(&a), "spy status alone does not grant the operation");
    def.spy = false;
    unit.EditGreatPerson().Set(GameCore::GreatPersonIndividualTypes(0), GameCore::GreatPersonClassTypes(4), 0);
    check(!IsSpy(def) && handler.CanUnitEverTeleport(&a), "Great Person");
    unit.EditGreatPerson().Set(GameCore::GreatPersonIndividualTypes(-1), unit.GetGreatPerson().GetClass(), 0);
    def.trader = true;
    check(handler.CanUnitEverTeleport(&a), "trader");
    def.trader = false;
    f.state.teleport_types.insert(2);
    check(handler.CanUnitEverTeleport(&a), "property");
    a.unit.type = -1;
    check(!handler.CanUnitEverTeleport(&a), "missing definition");
    a.unit.type = 2;
    check(!handler.CanStart(a, req, home, false), "non-city origin");
    f.centers();
    a.unit.remaining_q8 = 0;
    check(handler.CanStart(a, {}, {}, true) && !handler.CanStart(a, req, home, false),
          "visibility bypasses movement and origin");
    a.unit.remaining_q8 = 1;
    f.plot.owner = 1;
    check(!handler.CanStart(a, req, home, false), "foreign origin");
    def.spy = true;
    check(handler.CanStart(a, req, home, false), "spy origin exception");
    def.spy = false;
    def.trader = true;
    a.operations.espionage_operation = 1;
    check(GetOperation(a.operations) == 1 && handler.CanStart(a, req, home, false) &&
          !alt.CanStart(a, req, home, false) && alt.CanStart(a, req, {}, true),
          "only alternate handler checks active espionage");
    a.operations.espionage_operation = -1;
    check(alt.CanStart(a, req, home, false), "trader origin exception");
    check(!handler.IsValidTeleportDestination(nullptr, away) &&
          !handler.IsValidTeleportDestination(&a, init::invalid) &&
          !handler.IsValidTeleportDestination(&a, home) &&
          !handler.IsValidTeleportDestination(&a, port), "invalid, current and land district");
    auto& dest = f.yields.plots.at(f.remote);
    dest.owner = 1;
    check(!handler.IsValidTeleportDestination(&a, away), "foreign city without own destination");
    dest.owner = 0;
    f.status = 2;
    check(!handler.IsValidTeleportDestination(&a, away), "alternate placement");
    f.status = 1;
    check(a.CanStart(req) && f.validations.back() == 1, "manager dispatch and placement flag");
    check(!handler.CanStart(a, {}, home, false), "no result map");
    check(a.CanStart(f.request(city_hash), home, false, &f.results) &&
          f.results.arrays.at(targets) == Rebase::Locations{Hash(f.remote)}, "city list");
    a.unit.domain = 0;
    check(handler.IsValidTeleportDestination(&a, port), "naval district");
    f.capture.districts.at(1).key.SetOwner(PlayerTypes(1));
    check(!handler.IsValidTeleportDestination(&a, port), "foreign district");
    f.capture.districts.at(1).key.SetOwner(PlayerTypes(0));
    const std::vector<CaptureDistrict> extra{{{PlayerTypes(1), 5, ComponentID::DISTRICT}, -1, 0}, {{PlayerTypes(1), 6, ComponentID::DISTRICT}, f.harbor, 0}};
    f.districts.players[1] = extra;
    check(alt.CanStart(a, {}, home, false, &f.results) &&
          f.results.arrays.at(targets) == Rebase::Locations{Hash(f.harbor), Hash(f.remote), Hash(f.harbor)},
          "alive order, missing plot skipped and duplicates retained");
    const auto saved = f.results;
    f.status = 0;
    check(!handler.CanStart(a, {}, home, false, &f.results) && f.results == saved, "empty preview leaves results");
}

void city_start() {
    Fixture f;
    auto& a = f.add(2);
    auto& other = f.escort(a);
    const auto prior = *a.unit.formation;
    GameCore::Unit::Operations::TeleportToCity handler(f.state);
    ops::StartData data;
    handler.Start(a, f.request(city_hash), data);
    check(f.events.empty() && a.unit.formation == prior, "invalid target leaves formation alone");
    f.order.clear();
    handler.Start(a, f.request(city_hash, away), data);
    check(*a.unit.formation != prior && other.unit.formation == prior &&
          other.formation->formation.members == std::vector<Hash>{other.context.unit_id} &&
          a.formation->formation.members == std::vector<Hash>{a.context.unit_id} &&
          f.player.movement.formations.at(*a.unit.formation).GetLocation() == away, "live formation split");
    check(a.operations.location == away && other.operations.location == home &&
          other.unit.remaining_q8 == 512 && !a.unit.remaining_q8 && !data.action && !data.remove,
          "only the actor teleports and spends movement");
    check(f.order == std::vector<Hash>{1, city_hash, 2, 3, 4, 5, 6} && f.gameplay.calls == 0,
          "split, report, placement, finish");
    f.moves.placement = [](auto&, auto, auto, auto) { return 0; };
    f.order.clear();
    a.unit.remaining_q8 = 128;
    handler.Start(a, f.request(city_hash, home), data);
    check(a.operations.location == away && !a.unit.remaining_q8 &&
          f.order == std::vector<Hash>{city_hash, 6}, "failed placement still consumes moves");
}

void rebase_gates() {
    Fixture f;
    auto& a = f.add(1);
    GameCore::Unit::Operations::ReBase handler(f.state);
    const auto req = f.request(air_hash, away);
    const auto check_dest = [&] { return handler.CanStart(a, req, port, false); };
    const auto check_list = [&] { return handler.CanStart(a, {}, {}, false, &f.results); };
    a.unit.domain = 0;
    check(!handler.CanStart(a, {}, {}, true), "air only");
    a.unit.domain = 1;
    a.unit.remaining_q8 = 0;
    check(!handler.CanStart(a, {}, {}, true), "positive Q8 moves needed for preview");
    a.unit.remaining_q8 = 1;
    check(handler.CanStart(a, {}, {}, true) && !check_dest() && !check_list(), "no air bases");
    f.results.arrays[targets] = {999};
    check(!check_list() && f.results.arrays.at(targets).front() == 999, "empty preview preserves old results");
    const auto base = f.district(f.remote);
    f.district(f.map.GetPlotIndex(distant));
    check(check_dest() && !a.CanStart(f.request(air_hash, distant)) && check_list() &&
          !a.CanStart(f.request(air_hash)) && a.CanStart(f.request(air_hash), {}, false, &f.results) &&
          f.results.arrays.at(targets) == Rebase::Locations{Hash(f.remote)}, "double range inclusive");
    auto& district = f.capture.districts.at(0);
    district.complete = false;
    check(check_dest() && !check_list(), "explicit destination ignores completion");
    district.complete = true;
    district.pillaged = true;
    check(!check_dest(), "pillaged district");
    district.pillaged = false;
    f.pairs.AddChild(base, {PlayerTypes(0), 717, ComponentID::UNIT});
    check(!check_dest(), "full district");
    a.unit.activity = ops::intercept;
    check(check_dest() && !check_list(), "intercept override for full base");
    f.pairs.RemoveChild(base, {PlayerTypes(0), 717, ComponentID::UNIT});
    f.pairs.AddChild(base, f.air.units.front().GetComponentID());
    a.unit.activity = ops::awake;
    check(!check_dest() && check_list(), "current parent on explicit vs list path");
    f.pairs.Reset();
    auto& hostile = f.add(2, port);
    auto& enemy = f.units.at(hostile.context.unit_id);
    enemy.health.owner = 1;
    enemy.movement.combat = 10;
    f.capture.plots[f.remote].layer_zero.push_back(&enemy);
    check(!check_dest() && check_list(), "explicit enemy occupation checks destination");
    f.capture.plots[f.remote].layer_zero.clear();
    district.air_slots = 0;
    auto& carrier = f.add(0, away);
    f.air.units.back().definition_air_slots = 1;
    check(check_dest(), "carrier slot");
    f.pairs.AddChild({PlayerTypes(0), carrier.context.unit_id, ComponentID::UNIT}, {PlayerTypes(0), 99, ComponentID::UNIT});
    check(!check_dest(), "full carrier");
    f.pairs.Reset();
    f.air.units.back().definition_air_slots = 0;
    f.capture.plots[f.remote] = {7, 0, true, true};
    f.capture.definitions[7].air_slots = 1;
    f.hidden = f.remote;
    check(check_dest() && !check_list(), "explicit improvement ignores visibility and pillage");
    f.capture.improvement_plots = {7};
    f.capture.plots[7].layer_zero.push_back(&enemy);
    check(!check_dest(), "improvement occupation uses the type as index");
    f.capture.plots[7].layer_zero.clear();
    f.capture.plots[f.remote].improvement_owner = 1;
    check(!check_dest(), "foreign improvement");
    f.capture.plots[f.p->index] = {7, 0};
    const auto here = f.request(air_hash, home);
    check(!a.CanStart(here), "same location");
    a.unit.activity = ops::intercept;
    check(a.CanStart(here), "returning interceptor");
}

void rebase_start() {
    Fixture f;
    GameCore::Unit::Operations::ReBase handler(f.state);
    ops::StartData data;
    handler.Start(nullptr, {}, data);
    check(data.remove && !data.action, "null unit still removes operation");
    auto& a = f.add(1);
    data.remove = false;
    handler.Start(&a, f.request(air_hash), data);
    check(data.remove && f.events.empty(), "invalid coordinates remove only");
    const auto req = f.request(air_hash, away);
    data.remove = false;
    handler.Start(&a, req, data);
    check(data.remove && f.events.empty() && a.operations.location == home, "no base");
    const auto base = f.district(f.remote);
    f.air.BindAirPlacement(f.moves);
    data.remove = false;
    f.order.clear();
    check(a.CanStart(req), "legal aircraft request");
    handler.Start(&a, req, data);
    check(data.remove && !data.action && f.events.back() == ops::Event{ops::EventType::started, air_hash, 0}
          && f.order.back() == air_hash && f.pairs.GetParent(f.air.units[0].GetComponentID()) == base &&
          a.operations.location == away && !a.unit.remaining_q8 && f.gameplay.calls == 0,
          "pair and move before success report with no forced notice or RNG");
}
void queue() {
    Fixture f;
    auto& a = f.add(2);
    f.centers();
    const auto req = f.request(city_hash, away);
    check(a.Execute(req) == ops::Result::rejected_removed && a.operations.queue.empty() &&
          a.operations.location == home && a.unit.remaining_q8 == 512 && f.moved.empty(),
          "rejected order leaves movement unchanged");
    f.state.teleport_types.insert(2);
    check(a.Execute(req) == ops::Result::continued && a.operations.queue.empty() &&
          a.operations.location == away && !a.unit.remaining_q8 && !f.gameplay.calls,
          "full manager activation and completion");
}
} // namespace

int main() {
    try {
        archived_registry();
        registration();
        lookup();
        ocean_gates();
        teleport_parameters();
        teleport_gates();
        teleport_order();
        teleport_rejection();
        teleport_limit();
        placement();
        ocean_start();
        city_gates();
        city_start();
        rebase_gates();
        rebase_start();
        queue();
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
