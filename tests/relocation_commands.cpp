#include "c6/relocation_commands.hpp"
#include "c6/unit_operations.hpp"
#include "c6/discovery.hpp"
#include "construction_fixture.hpp"

#include <algorithm>
#include <stdexcept>

namespace {
using namespace c6;
using namespace c6::relocation_commands;
namespace ops = skip_turn;
namespace init = initialization;
constexpr PlotCoord near{7, 6}, far{10, 6};
using unit_commands::priority_target;

void check(bool ok, const char* why) {
    if (!ok) throw std::runtime_error(why);
}

struct Fixture : test::ConstructionFixture, ops::Effects {
    unit_lifetime::Manager lifetime{cities};
    init::GrantPlayer& player = grants.State(0);
    movement::Player& roster = player.movement;
    ops::MoveServices moves{roster, *this};
    ObjectPairing pairing;
    ImprovementCapture fields{0, true, map, pairing};
    Manager commands;
    State state{lifetime, commands, 1, 4};
    std::map<Hash, ops::Context> contexts;
    std::map<Hash, ops::Manager> managers;
    std::map<Hash, ops::PathCache> caches;
    std::map<Hash, ops::FormationState> views;
    std::map<Hash, movement::Placement> placements;
    std::vector<const movement::Unit*> residents;
    std::vector<ops::Event> events;
    std::vector<Hash> flags, order;
    int blocker_updates = 0;
    bool zoc = false;
    Int hidden = -1, blocked = -1, reject_flags = -1;
    const Int remote = map.GetPlotIndex(far);

    Fixture() {
        gameplay.Initialize(120);
        config.slots[0] = init::Slot{3, 0x1234, 0xabcd, init::major};
        grants.types.resize(2);
        for (Hash i = 0; i < 2; ++i) {
            auto& type = grants.types[i];
            type.hash = 100 + i;
            type.formation_class = i ? 0xf1c32241 : 0x9ad485f8;
            type.base_moves = 2;
            type.combat = i ? 0 : 20;
        }
        grants.plot = [&](const Unit&, const auto& plot) {
            init::PlacementPlot tile;
            tile.impassable = plot.index == blocked;
            tile.water = cities.plots[plot.index].water;
            return tile;
        };
        commands.worlds.relocation = &state;
        commands.Initialize();
        commands.hold_cycling = {{airlift, false}, {jump, false}, {paradrop, true}};
        state.fields = [&](Int owner) -> const ImprovementCapture& {
            check(owner == fields.player, "owner airfields");
            return fields;
        };
        state.placement = [&](const Actor& a) -> const movement::Placement& {
            const auto id = *a.operations.unit.formation;
            auto& rules = placements.try_emplace(id, map, roster.formations.at(id), roster.units, 0, 0)
                              .first->second;
            rules.players[0].player = &roster;
            for (Int i = 0; i < 2; ++i)
                rules.definitions[i].formation_class_hash = grants.types[i].formation_class;
            rules.delayed_death = [](auto&) { return false; };
            rules.occupants = [&](PlotCoord where, Int layer) -> movement::Occupants {
                residents.clear();
                for (auto key : grants.occupants.GetUnits(where, layer)) {
                    auto* unit = lifetime.EditUnit(key);
                    residents.push_back(unit ? &grants.State(unit->owner).movement.units.at(unit->id)
                                             : nullptr);
                }
                return residents;
            };
            return rules;
        };
        state.refresh = [&](auto& op) { bind(op); order.push_back(1); };
        state.signal = [&](Hash command, Unit& unit, PlotCoord target) {
            check((command == airlift || command == paradrop) && unit.operations.location == p->location &&
                  target == far, "signal before position change");
            order.push_back(2);
        };
        cities.plots[p->index].owner = 0;
        moves.in_zoc = [&](PlotCoord loc) { check(loc == p->location, "ZOC origin"); return zoc; };
        moves.water = [&](PlotCoord loc) { return cities.plots.at(map.GetPlotIndex(loc)).water; };
        moves.validate = [&](const auto& moving, PlotCoord where, Hash options, PlotCoord* alternate,
                             Int range, auto filter) {
            check(range == INT32_MAX && !filter, "default validation search");
            flags.push_back(options);
            if (Int(options) == reject_flags) return 2;
            for (const auto& [id, candidate] : roster.units) {
                if (&candidate == &moving)
                    return grants.IsValidLocation(player.units.at(id), where, options, alternate, range);
            }
            throw std::runtime_error("wrong roster");
        };
        moves.placement = [&](auto& op, auto dest, auto options, auto validation) {
            order.push_back(10 + options);
            return state.SetLandUnit(op, dest, options, validation);
        };
        auto& hooks = moves.ordinary;
        hooks.report_move = [&](auto& op, PlotCoord from) {
            const auto to = op.operations.location;
            check(from == p->location && op.formation->location == to &&
                  player.movement.formations.at(*op.unit.formation).GetLocation() == to &&
                  grants.occupants.IsUnitAt({0, op.context.unit_id}, to.x, to.y, op.unit.layer),
                  "layer and formation updated before movement report");
            order.push_back(3);
        };
        hooks.update_sight = [&](auto&, auto) { order.push_back(4); };
        hooks.improvement_moved = [&](auto&, auto) { order.push_back(5); };
        hooks.fortification_grants = [](auto) { return std::vector{3, -1, 1}; };
        hooks.aftermath = [&](auto& op, auto, auto) {
            check(op.operations.fortify_turns == 1, "ordered fortification grants");
            order.push_back(6);
        };
    }

    void bind(ops::Manager& op) {
        const auto group = *op.unit.formation;
        op.cache = &caches[group];
        op.formation = &views.try_emplace(group, roster.formations.at(group), op.operations.location,
            [this](Hash id) { return &managers.at(id); }).first->second;
    }

    Actor add(Int type = 0, PlotCoord where = {6, 6}) {
        auto& u = *grants.InitUnit(0, type, where);
        auto& ctx = contexts[u.id];
        ctx = {0, u.id, 0, -1, 1, 8, 10, true, true, true, false, false, true, true, 1, 1};
        ctx.map = &map;
        ctx.visible_to_owner = [&](const auto& plot) { return plot.index != hidden; };
        auto& moving = roster.units.at(u.id);
        moving.activity = ops::sleep;
        moving.modifiers.SetCanParadrop(true);
        moving.modifiers.SetJumpRange(4);
        auto& op = managers.try_emplace(u.id, moving, u.operations, nullptr, ctx, *this, nullptr, &moves)
                       .first->second;
        bind(op);
        return {op, u};
    }

    Actor escort(Actor& actor) {
        auto peer = add(1);
        const auto old = *peer.operations.unit.formation;
        cities.RemoveUnit(0, old, peer.unit.id);
        cities.DestroyFormation(0, old);
        peer.operations.unit.formation = actor.operations.unit.formation;
        actor.operations.formation->formation.members.push_back(peer.unit.id);
        bind(peer.operations);
        return peer;
    }

    void airfields() {
        state.building_prereqs = {"", "TECH_ADVANCED_FLIGHT", "TECH_ADVANCED_FLIGHT"};
        city.buildings.entries.resize(3);
        city.buildings.SetBuildingLocation(1, remote);
        for (auto i : {p->index, remote}) {
            fields.districts.push_back({{0, 2, Hash(i)}, i, 1});
            cities.plots[i].purchased = city.key;
        }
    }

    Request request(Hash hash, PlotCoord target = init::invalid) {
        Values values;
        if (target.IsValid())
            values.scalars = {{unit_operations::key::x, target.x}, {unit_operations::key::y, target.y}};
        Request out;
        check(commands.MakeRequest(hash, values, out), "location request");
        return out;
    }

    void Send(movement::Event event) override {
        if (event.type == movement::EventType::unit_exhausted) order.push_back(7);
    }
    void Send(Int, Hash, ops::Event event) override {
        events.push_back(event);
        if (event.type == unit_commands::command_started) order.push_back(event.subtype);
        else if (event.type == ops::EventType::activity) order.push_back(Hash(*event.first));
        else if (event.type == ops::EventType::movement_completed) order.push_back(8);
        else order.push_back(Hash(event.type));
    }
    std::optional<bool> CanStartOperation(Int, Int, Int) override { return {}; }
    void ProcessPending() override {}
    void UpdateEndTurnBlockingState(Int) override { ++blocker_updates; }
};

void modifiers() {
    movement::Unit unit;
    auto& m = unit.modifiers;
    check(!m.CanParadrop() && m.GetJumpRange() == 0, "initial movement modifiers");
    m.SetCanParadrop(true);
    m.SetJumpRange(-2);
    check(m.CanParadrop() && m.GetJumpRange() == -2, "signed jump range");
    AdjustUnitParadropAbility drop;
    check(drop.Initialize({}) && drop.Apply(unit) && !m.CanParadrop() &&
          drop.Remove(unit) && m.CanParadrop(), "missing CanDrop defaults false and removal inverts");
    check(drop.Initialize(true) && drop.Apply(unit) && m.CanParadrop() &&
          drop.Remove(unit) && !m.CanParadrop(), "remove true");
    AdjustUnitJumpAbility ability;
    check(ability.Initialize({}) && ability.Apply(unit) && !m.GetJumpRange() &&
          ability.Remove(unit) && m.GetJumpRange() == 1, "remove zero jump sets one");
    check(ability.Initialize(-1) && ability.range == -1 && ability.Initialize(1023) &&
          ability.Apply(unit) && m.GetJumpRange() == 3 && ability.Remove(unit) &&
          !m.GetJumpRange(), "signed Q8 conversion and logical negation");
}

void factories() {
    Fixture f;
    unit_commands::Manager registry;
    check(Airlift::Create(f.state)->GetHash() == airlift, "Airlift factory");
    Airlift::Register(registry, f.state);
    check(dynamic_cast<Airlift*>(registry.GetHandlerFromHash(airlift)), "Airlift registration");
    check(Jump::Create(f.state)->GetHash() == jump, "Jump factory");
    Jump::Register(registry, f.state);
    check(dynamic_cast<Jump*>(registry.GetHandlerFromHash(jump)), "Jump registration");
    check(Paradrop::Create(f.state)->GetHash() == paradrop, "Paradrop factory");
    Paradrop::Register(registry, f.state);
    check(dynamic_cast<Paradrop*>(registry.GetHandlerFromHash(paradrop)), "Paradrop registration");
}

void requests() {
    Fixture f;
    const auto verify = [&]<typename Handler>(Hash hash, Int slot) {
        Handler h(f.state);
        check(h.GetHash() == hash && h.GetCommandType(f.commands) == slot &&
              dynamic_cast<Handler*>(f.commands.GetHandler(slot)), "replacement at stock command slot");
        const auto fresh = std::dynamic_pointer_cast<Location>(h.MakeParameters());
        check(fresh && !fresh->target.IsValid(), "fresh location");
        auto r = f.request(hash, far);
        check(r.runtime_id == slot && dynamic_cast<Location&>(*r.parameters).target == far,
              "shared location from scalar values");
        check(h.MakeRequests(f.commands, near, r) && dynamic_cast<Location&>(*r.parameters).target == near &&
              r.runtime_id == (hash == airlift ? slot : f.commands.GetHandlerIDFromHash(priority_target)),
              "native typed helper command hash");
    };
    verify.operator()<Airlift>(airlift, 14);
    verify.operator()<Jump>(jump, 16);
    verify.operator()<Paradrop>(paradrop, 36);
}

void drop_locations() {
    Fixture f;
    auto a = f.add();
    const auto allowed = [&] { return f.state.CanDropOnLocation(a, far); };
    auto& limit = f.contexts.at(a.unit.id).plot_unit_limit;
    limit = 0;
    check(!f.state.CanDropOnLocation(a, init::invalid) && allowed(), "empty layer bypasses limit");
    f.grants.occupants.AddUnit({0, 123}, far, 1, f.map);
    check(allowed(), "other layer ignored");
    auto b = f.add(1, far);
    check(!allowed(), "nonempty list checks zero limit");
    limit = 1;
    check(allowed(), "different class");
    auto same = f.add(0, far);
    check(allowed(), "second resident ignored");
    f.grants.occupants.RemoveUnit({0, b.unit.id}, far, 0);
    check(!allowed(), "same class in first slot");
    limit = 2;
    check(allowed(), "unsigned limit greater than one");
    f.grants.occupants.RemoveUnit({0, same.unit.id}, far, 0);
    auto& foreign = f.grants.State(1);
    foreign.units.emplace(17, Unit{1, 1, 17});
    f.grants.occupants.AddUnit({1, 17}, far, 0, f.map);
    check(!allowed(), "foreign unit always blocks");
    f.grants.types[1].spy = true;
    check(allowed(), "foreign spy");
    f.grants.types[1].spy = false;
    f.grants.types[1].trader = true;
    check(allowed(), "foreign trader");
    foreign.units.erase(17);
    check(allowed(), "unresolved first resident");
}

void airfields() {
    Fixture f;
    auto a = f.add();
    f.airfields();
    Airlift lift(f.state);
    Paradrop drop(f.state);
    bool found = false;
    auto& home = f.fields.districts.front();
    home.complete = false;
    home.pillaged = true;
    lift.InspectSite(a, 1, *f.p, found);
    check(found && lift.IsValidAirliftLocation(a, near, 1), "site accepts incomplete district");
    found = false;
    f.city.buildings.entries[1].pillaged = true;
    lift.InspectSite(a, 1, *f.p, found);
    check(!found && !lift.IsValidAirliftLocation(a, near, 1), "pillaged building");
    drop.InspectAirfield(a, *f.p, found);
    check(found && drop.IsDepartingFromAirfield(a, near), "paradrop ignores building");
    f.cities.plots[f.p->index].city = true;
    check(!drop.IsDepartingFromAirfield(a, near), "city center excluded");
    f.city.buildings.entries[1].pillaged = false;
    check(lift.IsValidAirliftLocation(a, near, 1), "airlift site accepts center");
    home.key.owner = 1;
    check(!lift.IsValidAirliftLocation(a, near, 1), "foreign district");
    auto& site = f.fields.plots[f.p->index];
    site.type = 3;
    site.improvement_owner = 0;
    f.fields.definitions[3].air_slots = 1;
    check(!lift.IsValidAirliftLocation(a, near, -1) && drop.IsDepartingFromAirfield(a, near),
          "definition slots only suffice for paradrop");
    f.state.improvement_property[f.p->index] = 2;
    check(lift.IsValidAirliftLocation(a, near, -1), "positive dynamic property");
    site.pillaged = true;
    check(!lift.IsValidAirliftLocation(a, near, 1) && !drop.IsDepartingFromAirfield(a, near),
          "pillaged improvement");
    site.pillaged = false;
    TurnUnit occupant{a.operations.unit, a.unit.health, a.unit.operations};
    f.fields.at_war = [](Int) { return true; };
    f.fields.improvement_plots = {3};
    f.fields.plots[3].layer_zero.push_back(&occupant);
    check(!drop.IsDepartingFromAirfield(a, near), "occupation lookup passes type as plot");
}

void gates() {
    Fixture f;
    auto a = f.add();
    f.airfields();
    auto& move = a.operations.unit;
    Airlift lift(f.state);
    Jump blink(f.state);
    Paradrop drop(f.state);
    Request r = f.request(jump, far);
    Values out;
    auto accepted = [&](BaseHandler& h) { return h.CanStart(a, r, true, &out); };
    check(accepted(lift) && accepted(blink) && accepted(drop), "all eligible");
    for (BaseHandler* h : std::vector<BaseHandler*>{&lift, &blink, &drop}) {
        auto definition = f.commands.hold_cycling.extract(h->GetHash());
        check(!accepted(*h), "missing command definition");
        f.commands.hold_cycling.insert(std::move(definition));
        auto* group = a.operations.formation;
        a.operations.formation = nullptr;
        check(!accepted(*h), "missing formation");
        a.operations.formation = group;
        move.remaining_q8 = 0;
        check(!accepted(*h), "no moves in preview");
        move.remaining_q8 = 512;
    }
    move.modifiers.SetJumpRange(0);
    move.modifiers.SetCanParadrop(false);
    check(!accepted(blink) && !accepted(drop) && accepted(lift), "ability gates");
    move.modifiers.SetJumpRange(4);
    move.modifiers.SetCanParadrop(true);
    auto excluded = [&] { return !accepted(lift) && !accepted(drop) && accepted(blink); };
    move.domain = 0;
    check(excluded(), "sea");
    move.domain = 1;
    check(excluded(), "air");
    move.domain = 2;
    f.grants.types[0].spy = true;
    check(excluded(), "spy");
    f.grants.types[0].spy = false;
    f.grants.types[0].trader = true;
    check(excluded(), "trader");
    f.grants.types[0].trader = false;
    a.unit.great_person_class = a.unit.great_person_individual = 2;
    check(excluded(), "great person");
    a.unit.great_person_class = -1;
    move.remaining_q8 = 511;
    check(accepted(blink) && accepted(drop) && !blink.CanStart(a, r, false, &out) &&
          !drop.CanStart(a, r, false, &out) && lift.CanStart(a, r, false, &out),
          "full moves only after preview for jump and paradrop");
    check(out.strings.at(failures).size() == 2 &&
          out.strings.at(failures).front().ends_with("REQUIRES_FULL_MOVEMENT"), "failure strings append");
    move.remaining_q8 = 512;
    f.zoc = true;
    f.fields.districts.clear();
    f.cities.plots[f.p->index].owner = 1;
    check(!drop.CanStart(a, r, false, &out) && out.strings.at(failures).back().ends_with("FRIENDLY_TERRITORY"),
          "territory before ZOC");
    f.state.territory.suzerain = [](Int) { return 0; };
    check(!drop.CanStart(a, r, false, &out) && !blink.CanStart(a, r, false, &out) &&
          out.strings.at(failures)[3].ends_with("IN_ZOC") && out.strings.at(failures)[4].ends_with("IN_ZOC"),
          "suzerain territory and shared ZOC failure");
    check(!accepted(lift), "airlift preview checks departure");
}

void drop_targets() {
    Fixture f;
    auto a = f.add();
    Jump blink(f.state);
    Paradrop drop(f.state);
    Values out;
    const auto request = f.request(paradrop, far);
    f.hidden = f.remote;
    check(!drop.CanStart(a, request, false, &out) && !blink.CanStart(a, request, false, &out) &&
          f.flags.empty(), "explicit hidden target stops before placement");
    f.hidden = -1;
    check(!drop.CanStart(a, request, false, &out) && blink.CanStart(a, request, false, &out) &&
          f.flags == std::vector<Hash>{5, 4}, "short range");
    f.airfields();
    f.cities.plots[f.p->index].owner = -1;
    check(drop.CanStart(a, request, false, &out), "long range from airfield outside friendly land");
    f.cities.plots[f.remote].water = true;
    a.operations.unit.can_embark = true;
    Targets list;
    f.flags.clear();
    drop.InspectTarget(a, *f.map.GetPlot(far), list);
    check(list.empty() && f.flags.empty(), "water before placement in candidate list");
    check(!drop.CanStart(a, request, false, &out) && f.flags == std::vector<Hash>{5},
          "explicit water after placement");
    blink.InspectTarget(a, *f.map.GetPlot(far), list);
    check(list == Targets{f.remote} && f.flags.back() == 4, "jump can list water");
    f.cities.plots[f.remote].water = false;
    drop.InspectTarget(a, *f.map.GetPlot(far), list);
    check(list == Targets{f.remote, f.remote}, "paradrop target");
    f.fields.districts.clear();
    f.cities.plots[f.p->index].owner = 0;
    a.operations.unit.modifiers.SetJumpRange(1);
    f.hidden = f.neighbor(0)->index;
    f.blocked = f.neighbor(1)->index;
    auto selected = f.request(jump, f.neighbor(2)->location);
    check(!blink.CanStart(a, request, false, nullptr), "explicit jump distance");
    const auto empty = f.request(paradrop);
    check(drop.CanStart(a, empty, false, &out) && out.arrays[targets].size() == 4 &&
          f.commands.HoldCycling(a), "visible, valid neighbors excluding self");
    const auto expected = out.arrays.at(targets);
    check(blink.CanStart(a, Command{}, false, &out) && out.arrays.at(targets) == expected,
          "missing parameters select ordered neighbors");
    check(blink.CanStart(a, selected, false, nullptr), "selected jump target");
    f.reject_flags = 4;
    check(!blink.CanStart(a, selected, false, nullptr) && !blink.CanStart(a, empty, false, &out) &&
          out.arrays.at(targets) == expected, "empty list leaves existing results alone");
}

void lift_targets() {
    Fixture f;
    auto a = f.add();
    Airlift lift(f.state);
    Values out;
    f.airfields();
    auto r = f.request(airlift, far);
    f.blocked = f.remote;
    check(lift.CanStart(a, r, true, &out) && f.flags.empty(), "explicit airlift skips placement");
    Targets list;
    lift.InspectDistrictTarget(a, *f.map.GetPlot(far), list);
    check(list.empty(), "district target placement");
    f.blocked = -1;
    lift.InspectImprovementTarget(a, *f.map.GetPlot(far), list);
    lift.InspectDistrictTarget(a, *f.map.GetPlot(far), list);
    check(list == Targets{f.remote, f.remote}, "candidate duplicates retained");
    auto query = f.request(airlift);
    check(lift.CanStart(a, query, false, &out) && out.arrays[targets].size() == 7 &&
          out.arrays[targets].front() == f.remote, "only distant district enumerated");
    auto expected = out.arrays.at(targets);
    f.fields.improvement_plots = {-1, f.remote};
    f.fields.plots[f.remote] = {4, 0};
    f.state.improvement_property[f.remote] = 1;
    auto doubled = expected;
    doubled.insert(doubled.end(), expected.begin(), expected.end());
    check(lift.CanStart(a, query, true, &out) && out.arrays.at(targets) == doubled,
          "district then improvement even with overlap");
    f.fields.districts.back().complete = false;
    check(lift.CanStart(a, query, true, &out) && out.arrays.at(targets) == expected,
          "incomplete district excluded from enumeration");
    f.state.improvement_property[f.remote] = 0;
    check(!lift.CanStart(a, query, false, nullptr) && lift.CanStart(a, r, false, nullptr),
          "different explicit and enumeration gates");
    f.grants.occupants.AddUnit({0, 33}, far, 0, f.map);
    f.add(1, far);
    check(lift.CanStart(a, r, false, nullptr), "skip stale IDs and different friendly class");
    f.contexts.at(a.unit.id).plot_unit_limit = 5;
    f.add(0, far);
    check(!lift.CanStart(a, r, false, nullptr), "same class blocks even under limit");
    f.fields.districts.back().complete = true;
    f.city.buildings.entries[1].pillaged = true;
    f.city.buildings.SetBuildingLocation(2, f.remote);
    check(!lift.CanStart(a, query, false, nullptr), "first advanced flight prerequisite wins");
}

void placement() {
    Fixture f;
    auto a = f.add();
    auto& op = a.operations;
    f.blocked = f.remote;
    check(f.state.SetLandUnit(op, far, 1, 0) == 0 && a.unit.operations.location == f.p->location &&
          f.grants.layer_zero_counts.at(f.p->index) == 1 && f.order.empty(), "blocked land placement");
    f.blocked = -1;
    op.operations.needs_movement_completion = true;
    check(f.state.SetLandUnit(op, far, 1, 0) == 1 && !op.operations.needs_movement_completion &&
          f.order == std::vector<Hash>{8, 3, 4, 5, 6}, "completion before non-jump report");
    check(f.grants.layer_zero_counts.at(f.p->index) == 0 && f.grants.layer_zero_counts.at(f.remote) == 1 &&
          f.grants.occupants.GetUnitCount(far) == 1, "layer count updates");
}

void move_to_roster() {
    Fixture f;
    auto a = f.add();
    auto& op = a.operations;
    f.moves.placement = {};
    f.moves.ordinary.grants = &f.grants;
    f.grants.placement.report = [&](const Unit& unit, const init::PlacementReport& report) {
        check(&unit == &a.unit && report.event == 0x9deb82e7 && report.location == far,
              "distant option two uses direct location event");
        f.order.push_back(9);
    };
    op.operations.needs_movement_completion = true;
    check(ops::MoveExecution(op).SetUnit(op, far, 3, 0) == 1 &&
          f.grants.layer_zero_counts.at(f.p->index) == 0 && f.grants.layer_zero_counts.at(f.remote) == 1 &&
          f.order == std::vector<Hash>{8, 9, 3, 4, 5, 6}, "Move To uses live grants without an override");
}

void live_placement() {
    Fixture f;
    auto a = f.add();
    auto& op = a.operations;
    auto& g = f.grants;
    f.game.allocation = f.game.lists.ever_alive = f.game.lists.alive = {0, 1};
    for (Int id : {0, 1}) {
        f.processor.players[id].valid = f.processor.players[id].alive = true;
        f.game.players[id].encountered_units.resize(g.types.size());
    }
    visibility::Manager visibility{f.game};
    visibility::Discovery discovery{g, f.yields, 0};
    unit_sight::Manager sight{g, f.yields, visibility};
    f.game.visibility = &visibility;
    visibility.discovery = &discovery;
    visibility.Initialize(16, 12, true, false);
    visibility.ChangeVisibilityCount(1, f.remote, 1);
    g.unit_sight = &sight;
    a.unit.sight = 1;
    g.locally_visible = [](auto&, auto, bool arriving) { return arriving; };
    g.placement.report = [&](const Unit&, const init::PlacementReport& event) {
        f.order.push_back(event.event);
    };
    f.moves.ordinary.improvement_moved = [&](auto&, auto from) {
        check(from == f.p->location && !a.unit.vision.plots.empty() &&
              a.unit.vision.plots.front().plot == Hash(f.remote) &&
              visibility.GetVisibility(0).IsVisible(far), "live sight before improvement listener");
        f.order.push_back(5);
    };
    g.check_siege = [&](auto, auto) { f.order.push_back(9); };
    g.placement.rule_60 = [&](auto&, auto) { f.order.push_back(10); };
    g.placement.rule_68 = [&](auto&, auto) { f.order.push_back(11); };
    discovery.encountered = [&](Int viewer, Int type) {
        check(viewer == 1 && type == a.unit.type, "moving unit discovered by existing observer");
        f.order.push_back(12);
    };
    op.operations.needs_movement_completion = true;
    check(f.state.SetLandUnit(op, far, 5, 0) == 1 && op.operations.needs_movement_completion &&
          f.order == std::vector<Hash>{8, 0xc1300ee7, 0xcc6f2070, 3, 5, 6, 9, 10, 11, 12} &&
          f.game.players[1].HasEncountered(a.unit.type) && !f.gameplay.calls,
          "visibility, jump, sight, post-move rules and discovery");
}

void starts() {
    for (Hash hash : {airlift, jump, paradrop}) {
        Fixture f;
        auto a = f.add();
        auto peer = f.escort(a);
        f.airfields();
        auto& op = a.operations;
        auto& u = op.unit;
        auto* original = op.formation;
        op.operations.timer = 9;
        u.can_heal_after_action = true;
        f.order.clear();
        const auto r = f.request(hash, far);
        f.commands.Execute(a, r);
        check(a.unit.operations.location == far && !u.remaining_q8 &&
              !op.formation->formation.remaining_q8 && !op.operations.needs_movement_completion,
              "successful move and formation exhaustion");
        check(f.gameplay.seed == 120 && !f.gameplay.calls, "command consumed no RNG");
        if (hash == airlift) {
            check(op.formation == original && peer.unit.operations.location == far &&
                  !peer.operations.unit.remaining_q8 && f.grants.occupants.GetUnitCount(far) == 2 &&
                  f.grants.layer_zero_counts[f.remote] == 2, "airlift moves entire formation");
            check(u.activity == ops::sleep && f.order == std::vector<Hash>{
                  airlift, 0xa84839a6, 2, 11, 3, 4, 5, 6, 11, 3, 4, 5, 6, 7, 7, airlift},
                  "airlift event sequence");
            check(f.flags == std::vector<Hash>{5, 0, 0}, "airlift preflight then per-member validation");
        } else {
            check(op.formation != original && op.cache != peer.operations.cache &&
                  original->formation.members == std::vector<Hash>{peer.unit.id} &&
                  peer.unit.operations.location == f.p->location && peer.operations.unit.CanMove() &&
                  f.grants.occupants.GetUnitCount(far) == 1 && u.activity == ops::awake,
                  "solo move after split, escort stays");
            if (hash == paradrop) {
                check(f.order == std::vector<Hash>{1, paradrop, 0x2e056017, 2, 11, 3, 4, 5, 6, 7,
                      ops::awake, paradrop}, "paradrop signal and wake");
                check(f.flags == std::vector<Hash>{5, 5, 0} && op.operations.timer == 9,
                      "paradrop checks and timer");
            } else {
                check(f.order == std::vector<Hash>{1, jump, jump_activity, 15, 3, 4, 5, 6, 8, 7,
                      ops::awake, jump}, "jump activity and completion");
                check(f.flags == std::vector<Hash>{4, 5, 0} && op.operations.timer == 0 &&
                      u.eligible_to_heal && a.unit.health.eligible_to_heal,
                      "jump flags, automation and both healing views");
            }
        }
        if (hash != jump) {
            const auto& event = f.events.at(1);
            check(event.location == f.p->location && event.first == far.x && event.second == far.y,
                  "report carries original and requested coordinates");
        }
    }
}

void message() {
    Fixture f;
    auto a = f.add();
    auto& unit = a.unit;
    const auto id = unit.id;
    unit_commands::UnitCommand saved;
    unit_commands::Cache cache{f.commands,
        [&](Int owner, Hash key) { return owner == 0 && key == id ? &a : nullptr; },
        [](Int) { return true; }, [](Int) { return true; },
        [&](const auto& message) { saved = message; }};
    unit_commands::UnitCommands api{cache};
    Values input, out;
    input.scalars = {{unit_operations::key::x, far.x}, {unit_operations::key::y, far.y}};
    check(api.CanStart(0, id, jump, input, false, &out) &&
          !cache.GetCommandResults(0, id, jump, input, false, &out), "cache gates and separate results");
    api.Request(0, id, jump, input);
    f.hidden = f.remote;
    saved.Execute(cache);
    check(f.order.empty() && !f.blocker_updates && unit.operations.location == f.p->location,
          "late visibility rejection at message delivery");
    f.hidden = -1;
    a.operations.unit.eligible_to_heal = unit.health.eligible_to_heal = true;
    saved.Execute(cache);
    check(unit.operations.location == far && f.blocker_updates == 1 && !unit.health.eligible_to_heal &&
          !a.operations.unit.eligible_to_heal, "delivered jump clears healing and updates blocking");
}

void rejected() {
    Fixture f;
    auto a = f.add();
    f.airfields();
    Airlift lift(f.state);
    Paradrop drop(f.state);
    Jump blink(f.state);
    const auto r = f.request(airlift, far);
    f.reject_flags = 5;
    for (BaseHandler* h : std::vector<BaseHandler*>{&lift, &drop, &blink}) {
        h->Start(a, Command{});
        h->Start(a, r);
    }
    f.reject_flags = -1;
    f.add(0, far);
    lift.Start(a, r);
    drop.Start(a, r);
    blink.Start(a, r);
    check(f.order.empty() && a.operations.unit.remaining_q8 == 512 && a.unit.operations.location == f.p->location &&
          !f.gameplay.calls, "invalid, alternate and occupied destinations rejected before reports");

    Fixture late;
    auto b = late.add();
    late.airfields();
    auto& context = late.contexts.at(b.unit.id);
    context.turn_active = false;
    late.commands.Execute(b, late.request(paradrop, far));
    check(late.flags.empty() && late.order.empty(), "manager gate before command");
    context.turn_active = true;
    context.local_player = 1;
    late.state.signal = [&](Hash, Unit&, PlotCoord) { late.blocked = late.remote; };
    late.commands.Execute(b, late.request(paradrop, far));
    check(late.order == std::vector<Hash>{paradrop, 0x2e056017, 11, 7, ops::awake} &&
          b.unit.operations.location == late.p->location && !b.operations.unit.CanMove(),
          "late placement failure still spends moves, remote owner omits base report");
}
} // namespace

int main() {
    factories();
    ::modifiers();
    requests();
    drop_locations();
    airfields();
    gates();
    drop_targets();
    lift_targets();
    placement();
    move_to_roster();
    live_placement();
    starts();
    message();
    rejected();
}

#if 0 // XP2 scaffold
// GameCore::Unit::Commands::Airlift
// XP2 test 0x2d7e620
void test_0x2d7e620() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d7e620";
}
// XP2 test 0x2d7e570
void test_0x2d7e570() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d7e570";
}
// XP2 test 0x2d7e4c0
void test_0x2d7e4c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d7e4c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Commands::Jump
// XP2 test 0x2d8b3a0
void test_0x2d8b3a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d8b3a0";
}
// XP2 test 0x2d8b390
void test_0x2d8b390() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d8b390";
}
// XP2 test 0x2d8b380
void test_0x2d8b380() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d8b380";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Commands::Paradrop
// XP2 test 0x2d8de70
void test_0x2d8de70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d8de70";
}
// XP2 test 0x2d8de60
void test_0x2d8de60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d8de60";
}
// XP2 test 0x2d8de30
void test_0x2d8de30() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d8de30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitJumpAbility
// XP2 test 0x2438610
void test_0x2438610() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2438610";
}
// XP2 test 0x2614360
void test_0x2614360() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2614360";
}
// XP2 test 0x23d8210
void test_0x23d8210() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d8210";
}
// XP2 test 0x23d8220
void test_0x23d8220() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d8220";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitParadropAbility
// XP2 test 0x2436580
void test_0x2436580() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2436580";
}
// XP2 test 0x25958a0
void test_0x25958a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25958a0";
}
// XP2 test 0x23a95f0
void test_0x23a95f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a95f0";
}
// XP2 test 0x23a9600
void test_0x23a9600() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a9600";
}
#endif // XP2 scaffold
