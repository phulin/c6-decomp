#include "c6/player_grants.hpp"
#include "c6/religion_effects.hpp"
#include "c6/visibility.hpp"
#include "c6/improvement_entry.hpp"
#include "c6/clan_entry.hpp"
#include "c6/espionage.hpp"
#include "c6/unit_commands.hpp"
#include "c6/stats.hpp"
#include "c6/village.hpp"
#include "construction_fixture.hpp"

#include <iostream>

namespace {
using namespace c6;
namespace init = initialization;
using init::Id;
using init::Hash;
using improvement_entry::Damage;
using Health = combat::MeleeUnit;

void check(bool ok, const char* why) {
    if (!ok) throw std::runtime_error(why);
}

struct Fixture : test::ConstructionFixture, combat::HealthEffects {
    movement::Relations relations{3, {0, 0, 0}};
    improvement_entry::Rules rules{builder, relations, *this};
    init::GrantPlayer& player = grants.State(0);
    congress::Player delegate{};
    stats::Stats stats{player.treasury, delegate};
    init::StartingUnit* unit;
    std::vector<Id> trace;

    Fixture() {
        game.lists.alive = {2, 0, 1};
        for (Id id : game.lists.alive) {
            processor.players[id].valid = processor.players[id].alive = true;
            config.slots[id].level = id == 2 ? init::barbarian : init::major;
            builder.players[id] = {};
        }
        grants.types = {{.hash=5000}};
        grants.plot = [](const auto&, const auto&) { return init::PlacementPlot{}; };
        grants.entry = &rules;
        unit = grants.Create(0, 5000);
        rules.stats[0] = &stats;
        defs.improvements = {{0x7000}, {0x7001}, {0x7002}};
        builder.definitions.resize(3);
        builder.definitions[0].damage = 7;
        builder.definitions[0].adjacent_damage = 3;
        builder.definitions[0].track_visibility = 1;
    }

    void place(const Map::Plot* site, Id type, Id owner) {
        yields.plots.at(site->index).improvement = type;
        auto& record = cities.plots.at(site->index);
        record.improvement = type;
        record.improvement_owner = owner;
    }

    TurnUnit view() {
        return {player.movement.units.at(unit->id), unit->health, unit->operations, {}, nullptr,
                unit->operations.location, unit->type};
    }

    void DamageChanged(const Health&, Id value, Id, Id) override { trace.push_back(value); }
    void Kill(Health& actor, bool delay, Id owner) override {
        check(delay && owner == -1, "delayed unattributed death");
        actor.delayed_death = true;
        trace.push_back(-1);
    }
    bool HealOperationAtFront(const Health&) override { return false; }
    void ClearOperations(Health&) override { throw std::runtime_error("unexpected clear"); }
    void UnitHealed(const Health&, Id, Id) override {}
};

void properties() {
    Fixture f;
    auto& site = f.cities.plots.at(f.p->index);
    check(!f.unit->IsBarbarian(f.game) && !f.grants.types[0].IsMakeTradeRoute() &&
          f.builder.GetBarbarianCampImprovement() == -1 && !f.plot.IsGoodyHut(f.defs),
          "absent improvement and ordinary actor");
    f.place(f.p, 1, 2);
    f.plot.pillaged = true;
    f.defs.improvements[1].goody = true;
    check(f.plot.GetImprovementType() == 1 && site.GetImprovementOwner() == 2 &&
          f.plot.IsImprovementPillaged() && f.defs.improvements[1].IsGoody() && f.plot.IsGoodyHut(f.defs),
          "live improvement flags");
    auto& def = f.builder.definitions[1];
    def.camp = f.builder.definitions[2].camp = true;
    def.remove_on_entry = true;
    def.dispersal_gold = 6;
    def.on_remove = 0x7002;
    check(def.IsBarbarianCamp() && def.IsRemoveOnEntry() && def.GetDispersalGold() == 6 &&
          def.GetImprovementOnRemoveHash() == 0x7002 && f.builder.GetBarbarianCampImprovement() == 1,
          "first camp in definition order");
    f.player.modified_goody[1] = 2;
    f.player.dispersal_healing = 5;
    f.player.religion.dispersal_faith = 4;
    f.player.treasury.dispersal_gold_q8[1] = -1;
    check(f.player.GetModifiedGoody(1) == 2 && f.player.GetModifiedGoody(2) == -1 &&
          f.player.GetHealingFromDispersal() == 5 && f.player.religion.GetFaithFromDispersal() == 4 &&
          f.player.treasury.GetGoldDispersalForImprovmenet(1) == -1 &&
          !f.player.treasury.GetGoldDispersalForImprovmenet(0), "sparse modifiers");
}

void movement_damage() {
    Fixture f;
    auto& r = f.rules;
    f.place(f.p, 0, 1);
    f.place(f.neighbor(1), 0, 2);
    f.place(f.neighbor(2), 0, 1);
    auto& counter = f.tile.visibility_count;
    std::vector<Hash> changes;
    r.visibility_report = [&](const auto& plot, Hash event) {
        if (&plot == f.p) changes.push_back(event);
    };
    r.HandleImprovementVisUpdates(nullptr, 1);
    r.HandleImprovementVisUpdates(f.p, -1);
    check(counter == 0 && changes == std::vector<Hash>{0x6461324a}, "negative sum fires before clamp");
    for (int change : {1, 1, -1, -1}) r.HandleImprovementVisUpdates(f.p, change);
    check(counter == 0 && changes == std::vector<Hash>{0x6461324a, 0x6461324a, 0xb973bf06},
          "zero crossings only");
    Damage damage;
    f.other(1).pillaged = true;
    f.processor.players[1].alive = false;
    r.ApplyDamageAt(damage, nullptr, *f.p, 0, 1);
    r.ApplyDamageAt(damage, f.p, *f.p, 0, 1);
    r.ApplyDamageAt(damage, f.neighbor(1), *f.p, 0, 1);
    f.processor.players[1].alive = true;
    r.ApplyDamageAt(damage, f.p, *f.p, 1, 1);
    check(!damage.total, "invalid, dead, pillaged and own improvements");
    r.ApplyDamageAt(damage, f.p, *f.p, 0, 1);
    r.ApplyDamageAt(damage, f.neighbor(2), *f.p, 0, 1);
    check(damage.total == 10 && damage.by_owner[1] == 10 && counter == 1, "direct and adjacent properties");
    f.other(1).pillaged = false;
    auto actor = f.view();
    check(!r.UnitTakeMovementDamage(nullptr, f.p->location) && !r.UnitTakeMovementDamage(&actor, f.p->location),
          "absent or off-map");
    actor.location = f.p->location;
    check(!r.UnitTakeMovementDamage(&actor, init::invalid) && f.trace.empty(), "initial placement exempt");
    r.damage_signal = [&](const auto& unit, Id owner, Id points) {
        check(unit.health.damage == 13 && counter == 2, "damage and first scan precede signals");
        f.trace.push_back(100 * owner + points);
    };
    check(r.UnitTakeMovementDamage(&actor, f.p->location) == 26 && f.trace == std::vector<Id>{13, 203, 110} &&
          actor.movement_plot == f.p->index && counter == 1, "old scan adds to return but not health");
    f.trace.clear();
    actor.movement_plot.reset();
    actor.location = {0, 0};
    check(r.UnitTakeMovementDamage(&actor, f.p->location) == 13 && actor.health.damage == 13 &&
          actor.movement_plot == 0 && f.trace.empty(), "leaving a damaging tile still writes the property");
    r.damage_signal = {};
    actor.location = f.p->location;
    actor.health.damage = 97;
    check(r.UnitTakeMovementDamage(&actor, {0, 0}) == 13 && actor.health.delayed_death &&
          f.trace.back() == -1 && r.UnitTakeMovementDamage(&actor, f.p->location) == 0,
          "lethal damage requests delayed death and rejects later scans");
}

void initiation_rites() {
    // Selected rewards in c6-re/evidence/linux/camp-pantheon-accepted.json.
    Fixture f;
    auto& def = f.builder.definitions[1];
    def.camp = def.remove_on_entry = true;
    def.dispersal_gold = 50;
    f.place(f.p, 1, 2);
    f.player.treasury.SetGoldBalance(2560);
    f.player.dispersal_healing = 100;
    f.unit->health.damage = 66;
    religion_effects::AdjustPlayerFaithFromDispersal camp;
    check(camp.Initialize(50 * 256) && !camp.Apply(f.player.religion) &&
          f.player.religion.GetFaithFromDispersal() == 50 && !f.faith.players[0].GetFaithBalance(),
          "Initiation Rites modifier before camp activation");
    check(f.rules.UnitActivateImprovement(f.unit, f.p) && f.player.religion.GetFaithFromDispersal() == 50 &&
          f.faith.players[0].GetFaithBalance() == 12800 && f.player.treasury.GetGoldBalance() == 15360 &&
          !f.unit->health.damage && f.plot.improvement == -1, "camp grants faith, gold and healing");
}

void activation() {
    Fixture f;
    auto& r = f.rules;
    auto& def = f.builder.definitions[1];
    def.camp = true;
    def.dispersal_gold = 10;
    def.on_remove = 0x7002;
    f.place(f.p, 1, 2);
    auto& player = f.player;
    player.religion.dispersal_faith = 3;
    player.dispersal_healing = 6;
    player.treasury.dispersal_gold_q8[1] = -1;
    f.grants.economic = Economic{150};
    f.unit->health.damage = 20;
    check(!r.UnitActivateImprovement(nullptr, nullptr) && !r.UnitActivateImprovement(f.unit, f.p),
          "ordinary unit requires remove-on-entry");
    bool camp = false;
    r.enter_camp = [&](auto& unit, const auto& plot) { camp = &unit == f.unit && &plot == f.p; };
    r.clans_active = true;
    check(r.UnitActivateImprovement(f.unit, f.p) && camp && f.plot.improvement == 1, "clan entry bypass");
    r.clans_active = false;
    def.remove_on_entry = true;
    f.grants.types[0].trader = true;
    check(!r.UnitActivateImprovement(f.unit, f.p), "trader rejected");
    f.grants.types[0].trader = false;
    f.grants.types[0].religious_all = true;
    check(!r.UnitActivateImprovement(f.unit, f.p), "religious tag rejected");
    f.grants.types[0].religious_all = false;
    auto& live = f.game.players[0];
    live.initialized = true;
    live.modifiers.healing_from_dispersal = 9;
    live.hut_replacements.resize(3, -1);
    player_effects::Grants{live}.SetModifiedGoody(1, 2);
    f.defs.improvements[2].goody = true;
    f.config.slots[0].level = init::barbarian;
    check(!r.UnitActivateImprovement(f.unit, f.p), "barbarian rejected");
    f.config.slots[0].level = 0;
    check(!r.UnitActivateImprovement(f.unit, f.p), "major required for modified goody");
    f.config.slots[0].level = init::major;
    std::string order;
    r.activated = [&](auto*, const auto&, Id) { order += 'a'; };
    r.village = [&](auto* u, const auto&, Id type) {
        check(u == f.unit && type == 2, "modified village");
        order += 'v';
    };
    r.removed = [&](auto*, const auto&, Id type, Id previous, Id gold) {
        check(type == 1 && previous == 2 && gold == 13 && f.unit->health.damage == 11 &&
              f.plot.improvement == 1, "reward before removal");
        order += 'r';
    };
    r.cleared = [&](Id type, auto&) {
        check(type == 1 && f.plot.improvement == -1 && f.stats.GetBarbarianCampsCleared() == 1,
              "stats after removal and before replacement");
        order += 'c';
    };
    check(r.UnitActivateImprovement(f.unit, f.p) && order == "avrc" && f.plot.improvement == 2 &&
          f.unit->health.damage == 11 &&
          player.treasury.GetGoldBalance() == 13 * 256 && f.faith.players[0].GetFaithBalance() == 4 * 256,
          "Q8 modifier truncated before speed adjustment and replacement");
}

void owner_and_placement() {
    Fixture f;
    auto& def = f.builder.definitions[1];
    def.camp = true;
    def.dispersal_gold = 10;
    def.on_remove = 0x7002;
    f.grants.economic = Economic{150};
    f.player.religion.dispersal_faith = 3;
    f.place(f.p, 1, 2);
    check(f.rules.UnitActivateImprovement(nullptr, f.p) && f.plot.improvement == -1 &&
          f.player.treasury.GetGoldBalance() == 2560 && f.faith.players[0].GetFaithBalance() == 768 &&
          f.stats.GetBarbarianCampsCleared() == 0, "owner entry has no scaling, replacement or camp count");
    f.place(f.p, 1, 2);
    f.rules.clans_active = true;
    check(f.rules.UnitActivateImprovement(nullptr, f.p) && f.player.treasury.GetGoldBalance() == 2560,
          "clans suppress owner-only reward");
    f.rules.clans_active = false;
    f.place(f.p, 0, 1);
    f.unit->operations.location = f.p->location;
    f.rules.UnitMoved(*f.unit, {0, 0});
    check(f.unit->health.damage == 7 && f.view().movement_plot == f.p->index, "shared movement property");
    Fixture moving;
    auto& hut = moving.builder.definitions[1];
    hut.remove_on_entry = true;
    hut.dispersal_gold = 0;
    moving.player.dispersal_healing = 4;
    moving.player.religion.dispersal_faith = 4;
    moving.unit->health.damage = 10;
    moving.place(moving.p, 1, 2);
    moving.place(moving.neighbor(0), 0, 2);
    check(moving.grants.Set(*moving.unit, {0, 0}, false) && moving.grants.Set(*moving.unit, moving.p->location, false) &&
          moving.plot.improvement == -1 && moving.unit->health.damage == 13 &&
          !moving.faith.players[0].GetFaithBalance() && !moving.gameplay.calls && !moving.map_rng.calls,
          "zero gold skips faith and healing, placement applies neighboring damage");
}

void live_entry() {
    Fixture f;
    auto& def = f.builder.definitions[1];
    def.camp = true;
    f.place(f.p, 1, 2);
    f.rules.clans_active = true;
    ClanEntry clan{f.map};
    f.rules.clans = &clan;
    std::string events;
    clan.entered = [&](TurnUnit& actor) {
        check(&actor.health == &f.unit->health && actor.location == f.p->location, "clan actor");
        events += 'e';
    };
    clan.report = [&](Hash event, TurnUnit&) {
        check(event == 0xa06c349e, "camp report");
        events += 'r';
    };
    check(f.grants.Set(*f.unit, f.p->location, false) && events == "er" &&
          f.plot.improvement == 1, "live clan entry leaves camp intact");

    f.rules.clans_active = false;
    def.camp = false;
    def.remove_on_entry = true;
    f.player.modified_goody[1] = 2;
    f.defs.improvements[2].goody = true;
    village::GoodyHut hut{f.grants};
    hut.types = {{.weight=1, .improvement=2, .subtypes={{.index=3, .weight=1}}}};
    hut.plots = &f.yields;
    hut.Initialize(0);
    f.rules.villages[0] = &hut;
    hut.complete_movement = [&](auto& unit) {
        check(&unit == f.unit && f.plot.improvement == 1, "complete while on village");
        events += 'm';
    };
    hut.unit_triggered = [&](auto& unit, const auto& row) {
        check(&unit == f.unit && row.index == 3, "unit reward");
        events += 'u';
    };
    hut.plot_triggered = [&](const auto& site, const auto& row) {
        check(site.owner == 0 && site.city_id == 42 && row.index == 3, "city reward");
        events += 'p';
    };
    f.rules.UnitMoved(*f.unit, {0, 0});
    check(events == "ermu" && f.plot.improvement == -1 && hut.player_goodies.at(0) == 1,
          "unit receives modified goody before cleanup");
    f.place(f.p, 1, 0);
    check(f.rules.UnitActivateImprovement(nullptr, f.p) && events == "ermup" &&
          f.plot.improvement == -1 && hut.player_goodies.at(0) == 2, "owner shares player's goody history");
}

void dispersal() {
    Fixture f;
    Clans clans;
    BarbarianManager npc;
    ClanOperations rules{npc, f.builder};
    ClanDispersal action{rules, f.rules};
    const auto at = f.p->location;
    auto& tribe = npc.tribes.emplace_back();
    tribe.index = 3;
    tribe.camp = at;
    tribe.clan_techs = {1, 0, 2, 2};
    const auto saved = action.GetStolenTechs(tribe);
    tribe.clan_techs.pop_back();
    check(saved == std::vector<Id>{1, 0, 2, 2}, "copy stolen technologies");
    f.techs.definitions = {{40}, {40}, {40}};
    f.techs.nodes = {{0}, {1}, {2}};
    f.techs.boosts = {{0, 40}, {1, 40}, {2, 40}};
    auto& techs = f.player.techs;
    techs = research::PlayerTechs(f.techs);
    techs.acquired[0] = true;
    techs.boost_triggered[1] = true;
    std::string sequence;
    f.player.research_effects.boost = [&](auto kind, Id tech, Id, Id source) {
        check(tech == 2 && source == 9 && f.stats.GetBarbarianCampsCleared() == 1, "only missing boost");
        if (kind == research::BoostReport::triggered) sequence += 'b';
    };
    action.GrantBoostsFromStolenTechs(&tribe, -1);
    action.GrantBoostsFromStolenTechs(nullptr, 0);
    action.Start(nullptr);
    action.Start(f.unit);
    check(!action.GetDispersalXPReward() && !action.CanStart(*f.unit) && sequence.empty(), "missing command or actor");
    npc.clans = &clans;
    check(f.grants.Set(*f.unit, at, false), "place combatant");
    auto& movement = f.player.movement.units.at(f.unit->id);
    movement.combat = 0;
    movement.remaining_q8 = 512;
    f.place(f.p, 1, 2);
    auto& camp = f.builder.definitions[1];
    camp.camp = true;
    camp.on_remove = 0x7002;
    check(!action.CanStart(*f.unit), "noncombat dispersal");
    movement.combat = 10;
    movement.remaining_q8 = 0;
    check(!action.CanStart(*f.unit), "no moves left");
    movement.remaining_q8 = 512;
    check(action.CanStart(*f.unit), "active camp");
    f.player.dispersal_healing = 3;
    f.player.religion.dispersal_faith = 3;
    f.grants.economic = Economic{150};
    f.unit->health.damage = 8;
    f.defs.improvements[2].goody = true;
    f.player.modified_goody[1] = 2;
    village::GoodyHut hut{f.grants};
    f.rules.villages[0] = &hut;
    hut.types = {{1, 2, {{0, 1}}}};
    hut.Initialize(0);
    bool ready = false, notify = false;
    PromotionUnitType type{1, 0};
    PlayerPromotions promotions{f.gameplay, 10, {&type, 1}, {}};
    UnitExperience xp{*f.unit, f.unit->health, promotions, ready, notify};
    village::Experience experience{xp};
    hut.experience = [&](const auto&) -> village::Experience& { return experience; };
    hut.unit_triggered = [&](auto& unit, const auto&) {
        check(xp.points == 4 && unit.health.damage == 8, "experience before village before healing");
        sequence += 'v';
    };
    action.reward = 4;
    action.report = [&](Hash event, PlotCoord site, auto* unit, Id value) {
        check(site == at && !movement.remaining_q8, "moves spent before reports");
        if (event == 0xf391d7b3) sequence += 'p';
        else if (event == 0xd857b21b && unit == f.unit && value == 2 && f.plot.improvement == 1) sequence += 'u';
        else if (event == 0x45b517d6 && !unit && value == 4) sequence += 'f';
        else if (event == 0x45b517d6 && unit == f.unit && value == 3) sequence += 'h';
        else throw std::runtime_error("unexpected report");
    };
    action.destroyed = [&](Id old, auto* unit) {
        check(old == 1 && unit == f.unit && f.plot.improvement == 2 &&
              !f.stats.GetBarbarianCampsCleared(), "replacement before signal and count");
        sequence += 'd';
    };
    rules.report = [&](Hash event, PlotCoord site, Id id, Id player) {
        check(event == 0xe30b97a5 && site == at && id == 3 && player == 0, "tribe report");
        sequence += 't';
    };
    action.base_start = [&](auto&) { sequence += 'c'; };
    action.Start(f.unit);
    action.GrantBoostsFromStolenTechs(&tribe, 0);
    action.ClearCamp(at, 0, nullptr);
    check(sequence == "pudbtfvhc" && f.unit->health.damage == 5 && !action.CanStart(*f.unit) &&
          f.faith.players[0].GetFaithBalance() == 1024 && techs.boost_triggered[2] &&
          !techs.boost_triggered[0], "dispersal order and no repeated rewards");
    action.destroyed = {};
    f.place(f.p, 1, 2);
    sequence.clear();
    action.ClearCamp(at, 0, nullptr);
    check(sequence == "ptf" && f.faith.players[0].GetFaithBalance() == 2048 &&
          f.stats.GetBarbarianCampsCleared() == 2 && xp.points == 4, "unitless rewards");
}

void registered_clans() {
    namespace cmd = unit_commands;
    namespace ops = skip_turn;
    Fixture f;
    Clans clans;
    BarbarianManager npc;
    npc.clans = &clans;
    npc.names = {{0}};
    npc.types.resize(1);
    npc.types[0].raid_interval = 4;
    auto& tribe = npc.tribes.emplace_back();
    tribe.index = tribe.name = 0;
    tribe.stats.resize(1);
    tribe.camp = f.p->location;
    f.processor.turn = 5;
    f.builder.definitions[1].camp = true;
    f.builder.definitions[1].dispersal_gold = 10;
    ClanOperations rules{npc, f.builder};
    ClanDispersal action{rules, f.rules};
    cmd::Manager manager;
    manager.clans = &action;
    manager.Initialize();
    manager.RegisterRaidClan();
    manager.RegisterDisperseClan();
    auto* raid = dynamic_cast<cmd::RaidClan*>(manager.GetHandlerFromHash(cmd::raid_clan));
    auto* disperse = dynamic_cast<cmd::DisperseClan*>(manager.GetHandlerFromHash(cmd::disperse_clan));
    check(raid && disperse && raid->camp == 1 && disperse->camp == 1 && !disperse->xp, "bound clan definitions");
    struct Reports : ops::Effects {
        std::vector<Hash> seen;
        std::optional<bool> CanStartOperation(Id, Id, Id) override { return {}; }
        void Send(Id, movement::Id, ops::Event event) override {
            if (event.type == cmd::command_started) seen.push_back(event.subtype);
        }
        void ProcessPending() override {}
        void UpdateEndTurnBlockingState(Id) override {}
    } reports;
    ops::Context context{};
    context.unit_id = f.unit->id;
    context.tactical_commands = true;
    auto& movement = f.player.movement.units.at(f.unit->id);
    ops::Manager operations{movement, f.unit->operations, nullptr, context, reports};
    ClanEntry entry{f.map};
    std::array<PlotCoord, 1> cities{{{0, 0}}};
    entry.cities = [&](Id) { return std::span<const PlotCoord>(cities); };
    entry.is_ai = [](Id) { return true; };
    Id resolutions = 0;
    manager.Bind(entry, [&](TurnUnit& unit) {
        check(&unit.movement == &movement, "resolve same clan actor");
        ++resolutions;
        return cmd::Actor{operations, *f.unit};
    });
    f.rules.clans_active = true;
    f.rules.clans = &entry;
    check(f.grants.Set(*f.unit, f.p->location, false), "place actor");
    movement.remaining_q8 = 512;
    movement.combat = 10;
    f.place(f.p, 1, 2);
    auto enter = [&] { check(f.rules.UnitActivateImprovement(f.unit, f.p), "AI enters camp"); };
    enter();
    check(reports.seen.empty() && f.plot.improvement == 1 && movement.remaining_q8 == 512, "inactive gate");
    context.turn_active = true;
    resolutions = 0;
    enter();
    check(resolutions == 3 && reports.seen == std::vector<Hash>{cmd::raid_clan} &&
          f.plot.improvement == 1 && !movement.remaining_q8 && tribe.last_raid == 5 &&
          f.player.treasury.GetGoldBalance() == 2560, "two checks before raid and direct Start");
    movement.remaining_q8 = 512;
    resolutions = 0;
    enter();
    check(resolutions == 3 && reports.seen == std::vector<Hash>{cmd::raid_clan, cmd::disperse_clan} &&
          f.plot.improvement == -1 && !movement.remaining_q8 && f.stats.GetBarbarianCampsCleared() == 1 &&
          f.player.treasury.GetGoldBalance() == 2560, "raid cooldown selects registered dispersal");
}

void live_sight() {
    Fixture f;
    f.game.allocation = f.game.lists.ever_alive = f.game.lists.alive;
    visibility::Manager vis{f.game};
    f.game.visibility = &vis;
    vis.Initialize(16, 12, true, false);
    unit_sight::Manager vision{f.grants, f.yields, vis};
    f.grants.unit_sight = &vision;
    const auto& view = vis.GetVisibility(0);
    const auto center = f.p->index;
    const auto covered = [&](Id count) {
        check(view.GetVisibilityCount(center) == count, "center visibility");
        for (Id d = 0; d < 6; ++d)
            check(view.GetVisibilityCount(f.neighbor(d)->index) == count, "neighbor visibility");
    };
    f.unit->sight = 1;
    check(f.grants.Set(*f.unit, f.p->location, false) && f.unit->GetSightPlots().size() == 7, "add sight");
    covered(1);
    std::vector<Hash> reports;
    f.cities.removal_report = [&](Hash event, init::Occupant key, PlotCoord previous) {
        check(key == init::Occupant{0, f.unit->id} && previous == f.p->location &&
              !f.unit->operations.location.IsValid() && f.unit->GetSightPlots().empty() &&
              f.grants.layer_zero_counts.at(center) == 0, "reports follow removal");
        covered(0);
        reports.push_back(event);
    };
    auto& prior = f.cities.plots.at(center);
    prior.city = true;
    prior.district = 1;
    f.cities.Remove(*f.unit);
    f.cities.Remove(*f.unit);
    check(reports == std::vector<Hash>{0xd8adfd71, 0x8ee31e6f}, "city precedes district, remove once");
    prior.city = false;
    check(f.grants.Set(*f.unit, f.p->location, false), "replace");
    f.cities.Remove(*f.unit);
    check(reports == std::vector<Hash>{0xd8adfd71, 0x8ee31e6f, 0xd8adfd71, 0x4ce3627a}, "district removal");
    f.cities.owner_signal = [&](auto, auto, auto) { covered(prior.owner == 0 ? 0 : 1); };
    f.cities.SetOwner(*f.p, 0, 42);
    covered(1);
    f.builder.SetImprovementOwner(*f.p, 0);
    covered(2);
    f.cities.SetOwner(*f.p, -1, init::none);
    covered(1);
    f.builder.SetImprovementOwner(*f.p, -1);
    covered(0);
    check(view.IsRevealed(center) && f.plot.owner == -1 && f.plot.city_id == init::none, "persistent discovery");
}

void annex() {
    Fixture f;
    std::vector<WorkerPlot> plots{{f.city.identity.location}};
    std::array<WorkerYield, 1> yields{{{0}}};
    f.cities.workers = [&](auto& city) {
        WorkerInputs inputs{city.key, plots, yields};
        inputs.food_surplus_q8 = [] { return 0; };
        inputs.get_yield = [](Id, Id, Id) { return 1; };
        return inputs;
    };
    f.place(f.p, 1, 0);
    f.plot.owner = -1;
    f.builder.definitions[1].camp = true;
    f.builder.definitions[1].dispersal_gold = 10;
    f.cities.AnnexPlot(f.city, f.p->location);
    check(f.plot.owner == 0 && f.plot.city_id == 42 && f.plot.improvement == -1 &&
          f.player.treasury.GetGoldBalance() == 2560, "annexation activates improvement for new owner");
}

} // namespace

int main() {
    try {
        properties();
        movement_damage();
        initiation_rites();
        activation();
        owner_and_placement();
        live_entry();
        dispersal();
        registered_clans();
        live_sight();
        annex();
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}

#if 0 // XP2 scaffold
// GameCore::Definition::Improvement
// XP2 test 0x223a0a0
void test_0x223a0a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x223a0a0";
}
// XP2 test 0x227d350
void test_0x227d350() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x227d350";
}
// XP2 test 0x227d480
void test_0x227d480() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x227d480";
}
// XP2 test 0x2282070
void test_0x2282070() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2282070";
}
// XP2 test 0x223a2e0
void test_0x223a2e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x223a2e0";
}
// XP2 test 0x1fccd10
void test_0x1fccd10() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fccd10";
}
// XP2 test 0x22dd8a0
void test_0x22dd8a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22dd8a0";
}
// XP2 test 0x1ffbfc0
void test_0x1ffbfc0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1ffbfc0";
}
// XP2 test 0x20e2c30
void test_0x20e2c30() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x20e2c30";
}
// XP2 test 0x2a3e1e0
void test_0x2a3e1e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a3e1e0";
}
// XP2 test 0x223a2f0
void test_0x223a2f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x223a2f0";
}
// XP2 test 0x2a3e070
void test_0x2a3e070() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a3e070";
}
// XP2 test 0x223a310
void test_0x223a310() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x223a310";
}
// XP2 test 0x223a330
void test_0x223a330() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x223a330";
}
// XP2 test 0x223a340
void test_0x223a340() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x223a340";
}
// XP2 test 0x223a350
void test_0x223a350() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x223a350";
}
// XP2 test 0x2a3e110
void test_0x2a3e110() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a3e110";
}
// XP2 test 0x223a370
void test_0x223a370() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x223a370";
}
// XP2 test 0x2a3dff0
void test_0x2a3dff0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a3dff0";
}
// XP2 test 0x223a390
void test_0x223a390() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x223a390";
}
// XP2 test 0x2a3dfe0
void test_0x2a3dfe0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a3dfe0";
}
// XP2 test 0x223a3b0
void test_0x223a3b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x223a3b0";
}
// XP2 test 0x26d4490
void test_0x26d4490() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x26d4490";
}
// XP2 test 0x223a3d0
void test_0x223a3d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x223a3d0";
}
// XP2 test 0x2882f10
void test_0x2882f10() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2882f10";
}
// XP2 test 0x223a3f0
void test_0x223a3f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x223a3f0";
}
// XP2 test 0x2a3e040
void test_0x2a3e040() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a3e040";
}
// XP2 test 0x223a410
void test_0x223a410() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x223a410";
}
// XP2 test 0x21d5e80
void test_0x21d5e80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21d5e80";
}
// XP2 test 0x223a430
void test_0x223a430() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x223a430";
}
// XP2 test 0x21ff060
void test_0x21ff060() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21ff060";
}
// XP2 test 0x223a440
void test_0x223a440() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x223a440";
}
// XP2 test 0x2a3e060
void test_0x2a3e060() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a3e060";
}
// XP2 test 0x21ff0d0
void test_0x21ff0d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21ff0d0";
}
// XP2 test 0x2a3e0c0
void test_0x2a3e0c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a3e0c0";
}
// XP2 test 0x223a450
void test_0x223a450() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x223a450";
}
// XP2 test 0x223a470
void test_0x223a470() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x223a470";
}
// XP2 test 0x2bcae50
void test_0x2bcae50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2bcae50";
}
// XP2 test 0x223a490
void test_0x223a490() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x223a490";
}
// XP2 test 0x223a4b0
void test_0x223a4b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x223a4b0";
}
// XP2 test 0x21d5e90
void test_0x21d5e90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21d5e90";
}
// XP2 test 0x223a4c0
void test_0x223a4c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x223a4c0";
}
// XP2 test 0x223a4d0
void test_0x223a4d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x223a4d0";
}
// XP2 test 0x21ff110
void test_0x21ff110() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21ff110";
}
// XP2 test 0x21ff130
void test_0x21ff130() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21ff130";
}
// XP2 test 0x20f3fc0
void test_0x20f3fc0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x20f3fc0";
}
// XP2 test 0x1fe5b50
void test_0x1fe5b50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fe5b50";
}
// XP2 test 0x21ff1b0
void test_0x21ff1b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21ff1b0";
}
// XP2 test 0x2a3e020
void test_0x2a3e020() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a3e020";
}
// XP2 test 0x223a4e0
void test_0x223a4e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x223a4e0";
}
// XP2 test 0x2bcad80
void test_0x2bcad80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2bcad80";
}
// XP2 test 0x223a4f0
void test_0x223a4f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x223a4f0";
}
// XP2 test 0x242fe60
void test_0x242fe60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x242fe60";
}
// XP2 test 0x21ff1f0
void test_0x21ff1f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21ff1f0";
}
// XP2 test 0x2a3e050
void test_0x2a3e050() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a3e050";
}
// XP2 test 0x223a500
void test_0x223a500() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x223a500";
}
// XP2 test 0x2882f00
void test_0x2882f00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2882f00";
}
// XP2 test 0x223a520
void test_0x223a520() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x223a520";
}
// XP2 test 0x2a3dfd0
void test_0x2a3dfd0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a3dfd0";
}
// XP2 test 0x223a540
void test_0x223a540() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x223a540";
}
// XP2 test 0x20e09a0
void test_0x20e09a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x20e09a0";
}
// XP2 test 0x223a560
void test_0x223a560() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x223a560";
}
// XP2 test 0x28e0b50
void test_0x28e0b50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x28e0b50";
}
// XP2 test 0x21ff210
void test_0x21ff210() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21ff210";
}
// XP2 test 0x2a81220
void test_0x2a81220() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a81220";
}
// XP2 test 0x21ff250
void test_0x21ff250() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21ff250";
}
// XP2 test 0x26d1580
void test_0x26d1580() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x26d1580";
}
// XP2 test 0x21ff2c0
void test_0x21ff2c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21ff2c0";
}
// XP2 test 0x2bf5620
void test_0x2bf5620() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2bf5620";
}
// XP2 test 0x223a570
void test_0x223a570() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x223a570";
}
// XP2 test 0x223a580
void test_0x223a580() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x223a580";
}
// XP2 test 0x223a5a0
void test_0x223a5a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x223a5a0";
}
// XP2 test 0x2a3e1f0
void test_0x2a3e1f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a3e1f0";
}
// XP2 test 0x223a5c0
void test_0x223a5c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x223a5c0";
}
// XP2 test 0x2a3e200
void test_0x2a3e200() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a3e200";
}
// XP2 test 0x223a5e0
void test_0x223a5e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x223a5e0";
}
// XP2 test 0x2a3e010
void test_0x2a3e010() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a3e010";
}
// XP2 test 0x223a600
void test_0x223a600() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x223a600";
}
// XP2 test 0x2a3dfc0
void test_0x2a3dfc0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a3dfc0";
}
// XP2 test 0x223a610
void test_0x223a610() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x223a610";
}
// XP2 test 0x223a630
void test_0x223a630() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x223a630";
}
// XP2 test 0x223a640
void test_0x223a640() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x223a640";
}
// XP2 test 0x21ff330
void test_0x21ff330() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21ff330";
}
// XP2 test 0x2a3e470
void test_0x2a3e470() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a3e470";
}
// XP2 test 0x223a650
void test_0x223a650() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x223a650";
}
// XP2 test 0x281fc20
void test_0x281fc20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x281fc20";
}
// XP2 test 0x223a660
void test_0x223a660() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x223a660";
}
// XP2 test 0x2870f90
void test_0x2870f90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2870f90";
}
// XP2 test 0x223a670
void test_0x223a670() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x223a670";
}
// XP2 test 0x2bf6a60
void test_0x2bf6a60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2bf6a60";
}
// XP2 test 0x21ff3a0
void test_0x21ff3a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21ff3a0";
}
// XP2 test 0x21d5e20
void test_0x21d5e20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21d5e20";
}
// XP2 test 0x223a690
void test_0x223a690() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x223a690";
}
// XP2 test 0x21d5dc0
void test_0x21d5dc0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21d5dc0";
}
// XP2 test 0x2296f70
void test_0x2296f70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2296f70";
}
// XP2 test 0x2a414c0
void test_0x2a414c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a414c0";
}
// XP2 test 0x22972f0
void test_0x22972f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22972f0";
}
// XP2 test 0x2a3e0a0
void test_0x2a3e0a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a3e0a0";
}
// XP2 test 0x2297670
void test_0x2297670() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2297670";
}
// XP2 test 0x1fe2630
void test_0x1fe2630() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fe2630";
}
// XP2 test 0x2297730
void test_0x2297730() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2297730";
}
// XP2 test 0x1fe2620
void test_0x1fe2620() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fe2620";
}
// XP2 test 0x2297760
void test_0x2297760() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2297760";
}
// XP2 test 0x21d5e30
void test_0x21d5e30() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21d5e30";
}
// XP2 test 0x2297790
void test_0x2297790() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2297790";
}
// XP2 test 0x29f24d0
void test_0x29f24d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x29f24d0";
}
// XP2 test 0x22977c0
void test_0x22977c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22977c0";
}
// XP2 test 0x2a3e1c0
void test_0x2a3e1c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a3e1c0";
}
// XP2 test 0x2297ab0
void test_0x2297ab0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2297ab0";
}
// XP2 test 0x2a3e080
void test_0x2a3e080() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a3e080";
}
// XP2 test 0x2297e30
void test_0x2297e30() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2297e30";
}
// XP2 test 0x21d5ea0
void test_0x21d5ea0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21d5ea0";
}
// XP2 test 0x22981b0
void test_0x22981b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22981b0";
}
// XP2 test 0x21d5fa0
void test_0x21d5fa0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21d5fa0";
}
// XP2 test 0x2298270
void test_0x2298270() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2298270";
}
// XP2 test 0x21d5f40
void test_0x21d5f40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21d5f40";
}
// XP2 test 0x2298560
void test_0x2298560() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2298560";
}
// XP2 test 0x2a3e0d0
void test_0x2a3e0d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a3e0d0";
}
// XP2 test 0x2298620
void test_0x2298620() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2298620";
}
// XP2 test 0x21d5d70
void test_0x21d5d70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21d5d70";
}
// XP2 test 0x2298910
void test_0x2298910() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2298910";
}
// XP2 test 0x21d5e10
void test_0x21d5e10() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21d5e10";
}
// XP2 test 0x22989d0
void test_0x22989d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22989d0";
}
// XP2 test 0x231ca30
void test_0x231ca30() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x231ca30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Rules::Improvements::Instance
// XP2 test 0x2bec190
void test_0x2bec190() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2bec190";
}
// XP2 test 0x2bea8f0
void test_0x2bea8f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2bea8f0";
}
// XP2 test 0x2bea8c0
void test_0x2bea8c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2bea8c0";
}
// XP2 test 0x2bea8e0
void test_0x2bea8e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2bea8e0";
}
// XP2 test 0x2bec1b0
void test_0x2bec1b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2bec1b0";
}
// XP2 test 0x2bea960
void test_0x2bea960() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2bea960";
}
// XP2 test 0x2bea920
void test_0x2bea920() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2bea920";
}
// XP2 test 0x2bea930
void test_0x2bea930() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2bea930";
}
#endif // XP2 scaffold
