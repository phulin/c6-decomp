#include "GameCore/Player/Religion/ArchiveValues.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "PlayerAmountEffectFixture.hpp"
#include "Simulation/Movement/Relations.hpp"
#include "Simulation/TurnUnit.hpp"
#include "GameCore/City/Citizens.hpp"
#include "ResearchFixture.hpp"
#include "GameEffects/Effects/PlayerGrants.hpp"
#include "GameEffects/Effects/Religion.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Improvement/Entry.hpp"
#include "GameCore/Barbarian/ClansManager.hpp"
#include "GameCore/Player/Espionage.hpp"
#include "GameCore/Unit/Commands/Handlers.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Goody_Hut.hpp"
#include "ConstructionFixture.hpp"

#include <iostream>

namespace {
using namespace Simulation;
namespace init = Initialization;
using init::Id;
using init::Hash;
using ImprovementEntry::Damage;
using Health = Combat::MeleeUnit;

void check(bool ok, const char* why) {
    if (!ok) throw std::runtime_error(why);
}

struct Fixture : Test::ConstructionFixture, Combat::HealthEffects {
    Simulation::Movement::Relations relations{3, {0, 0, 0}};
    ImprovementEntry::Rules rules{builder, relations, *this};
    init::GrantPlayer& player = grants.State(0);
    GameCore::Player::Congress delegate{};
    GameCore::Player::Stats stats{player.treasury, delegate};
    GameCore::Unit::Instance* unit;
    std::vector<Id> trace;

    Fixture() {
        game.lists.alive = {2, 0, 1};
        for (Id id : game.lists.alive) {
            processor.players[id].valid = processor.players[id].alive = true;
            config.slots[id].level = id == 2 ? init::barbarian : init::major;
            builder.players.try_emplace(id);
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

    void place(const GameCore::Map::IInstance::Plot* site, Id type, Id owner) {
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
    f.game.players[0].hut_replacements = {-1, 2, -1};
    f.player.dispersal_healing = 5;
    f.player.religion.Values().dispersal_faith = 4;
    f.player.treasury.ChangeGoldDispersalForImprovement(1, -1);
    check(int(f.game.players[0].GetModifiedGoody(GameCore::ImprovementTypes(1))) == 2 &&
          int(f.game.players[0].GetModifiedGoody(GameCore::ImprovementTypes(2))) == -1 &&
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
    const auto counter = [&] {
        return f.plot.GetDynamicProperties(PlotYield::improvement_properties).at(0xd4c291d2).AsInt();
    };
    std::vector<Hash> changes;
    r.visibility_report = [&](const auto& plot, Hash event) {
        if (&plot == f.p) changes.push_back(event);
    };
    r.HandleImprovementVisUpdates(nullptr, 1);
    r.HandleImprovementVisUpdates(f.p, -1);
    check(counter() == 0 && changes == std::vector<Hash>{0x6461324a}, "negative sum fires before clamp");
    for (int change : {1, 1, -1, -1}) r.HandleImprovementVisUpdates(f.p, change);
    check(counter() == 0 && changes == std::vector<Hash>{0x6461324a, 0x6461324a, 0xb973bf06},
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
    check(damage.total == 10 && damage.by_owner[1] == 10 && counter() == 1, "direct and adjacent properties");
    f.other(1).pillaged = false;
    auto actor = f.view();
    check(!r.UnitTakeMovementDamage(nullptr, f.p->location) && !r.UnitTakeMovementDamage(&actor, f.p->location),
          "absent or off-map");
    actor.location = f.p->location;
    check(!r.UnitTakeMovementDamage(&actor, init::invalid) && f.trace.empty(), "initial placement exempt");
    r.damage_signal = [&](const auto& unit, Id owner, Id points) {
        check(unit.health.damage == 13 && counter() == 2, "damage and first scan precede signals");
        f.trace.push_back(100 * owner + points);
    };
    check(r.UnitTakeMovementDamage(&actor, f.p->location) == 26 && f.trace == std::vector<Id>{13, 203, 110} &&
          actor.movement_plot == f.p->index && counter() == 1, "old scan adds to return but not health");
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
    Test::GrantAmountFixture live{f};
    auto camp = Test::CreateAmount<GameEffects::Effects::AdjustPlayerFaithFromDispersal>(live, "50");
    check(!camp->Apply(live.recipient, 1) &&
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
    player.religion.Values().dispersal_faith = 3;
    player.dispersal_healing = 6;
    player.treasury.ChangeGoldDispersalForImprovement(1, -1);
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
    live.SetModifiedGoody(GameCore::ImprovementTypes(1), GameCore::ImprovementTypes(2));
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
    f.player.religion.Values().dispersal_faith = 3;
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
    moving.player.religion.Values().dispersal_faith = 4;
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
    f.game.players[0].hut_replacements = {-1, 2, -1};
    f.defs.improvements[2].goody = true;
    GameCore::Player::Goody_Hut hut{f.grants};
    hut.types = {{.weight=1, .improvement=2, .subtypes={{.index=3, .weight=1}}}};
    hut.plots = &f.yields;
    hut.Initialize(0);
    auto& player = f.game.players[0];
    player.id = 0;
    player.game = &f.game;
    f.game.grants = &f.grants;
    check(!player.GetGoodyHut() && !player.EditGoodyHut(), "no village binding");
    f.rules.villages[0] = &hut;
    check(player.EditGoodyHut() == &hut && player.GetGoodyHut() == &hut &&
          !f.gameplay.calls, "live village owner without random draws");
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
    check(events == "ermu" && f.plot.improvement == -1 && hut.PlayerGoodies().at(0) == 1,
          "unit receives modified goody before cleanup");
    f.place(f.p, 1, 0);
    check(f.rules.UnitActivateImprovement(nullptr, f.p) && events == "ermup" &&
          f.plot.improvement == -1 && hut.PlayerGoodies().at(0) == 2, "owner shares player's goody history");
}

void dispersal() {
    Fixture f;
    GameCore::Barbarian::ClansManager clans;
    GameCore::Barbarian::Manager npc;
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
    Simulation::Test::SetResearchNodes(f.techs, {{0}, {1}, {2}});
    f.techs.boosts = {{0, 40}, {1, 40}, {2, 40}};
    auto& techs = f.player.techs;
    techs = GameCore::Player::Techs(f.techs);
    techs.acquired[0] = true;
    techs.boost_triggered[1] = true;
    std::string sequence;
    f.player.research_effects.boost = [&](auto kind, Id tech, Id, Id source) {
        check(tech == 2 && source == 9 && f.stats.GetBarbarianCampsCleared() == 1, "only missing boost");
        if (kind == Research::BoostReport::triggered) sequence += 'b';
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
    f.player.religion.Values().dispersal_faith = 3;
    f.grants.economic = Economic{150};
    f.unit->health.damage = 8;
    f.defs.improvements[2].goody = true;
    f.game.players[0].hut_replacements = {-1, 2, -1};
    GameCore::Player::Goody_Hut hut{f.grants};
    f.rules.villages[0] = &hut;
    hut.types = {{1, 2, {{0, 1}}}};
    hut.Initialize(0);
    bool ready = false, notify = false;
    PromotionUnitType type{1, 0};
    PlayerPromotions promotions{f.gameplay, 10, {&type, 1}, {}};
    GameCore::Unit::Experience xp{*f.unit, f.unit->health, promotions, ready, notify};
    Village::Experience experience{xp};
    hut.experience = [&](const auto&) -> Village::Experience& { return experience; };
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
    namespace cmd = UnitCommands;
    namespace ops = SkipTurn;
    Fixture f;
    GameCore::Barbarian::ClansManager clans;
    GameCore::Barbarian::Manager npc;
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
    GameCore::XP2::Unit::Commands::Manager manager;
    manager.clans = &action;
    manager.Initialize();
    manager.RegisterRaidClan();
    manager.RegisterDisperseClan();
    auto* raid = dynamic_cast<GameCore::Unit::Commands::RaidClan*>(manager.GetHandlerFromHash(cmd::raid_clan));
    auto* disperse = dynamic_cast<GameCore::Unit::Commands::DisperseClan*>(manager.GetHandlerFromHash(cmd::disperse_clan));
    check(raid && disperse && raid->camp == 1 && disperse->camp == 1 && !disperse->xp, "bound clan definitions");
    struct Reports : ops::Effects {
        std::vector<Hash> seen;
        std::optional<bool> CanStartOperation(Id, Id, Id) override { return {}; }
        void Send(Id, Simulation::Movement::Id, ops::Event event) override {
            if (event.type == cmd::command_started) seen.push_back(event.subtype);
        }
        void ProcessPending() override {}
        void UpdateEndTurnBlockingState(Id) override {}
    } reports;
    ops::Context context{};
    context.unit_id = f.unit->id;
    context.tactical_commands = true;
    auto& movement = f.player.movement.units.at(f.unit->id);
    GameCore::Unit::Operations::Manager operations{movement, f.unit->operations, nullptr, context, reports};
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
    GameCore::Map::Player::Visibility::Manager vis{f.game};
    f.game.visibility = &vis;
    vis.Initialize(16, 12, true, false);
    GameCore::Unit::Sight::Manager vision{f.grants, f.yields, vis};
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
    f.cities.removal_report = [&](Hash event, GameCore::Player::ComponentID key, PlotCoord previous) {
        check(key == GameCore::Player::ComponentID{GameCore::PlayerTypes(0), f.unit->id, GameCore::Player::ComponentID::UNIT} && previous == f.p->location &&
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
    f.cities.yield_rules = &f.yields;
    std::vector<WorkerPlot> plots{{f.city.identity.location}};
    std::array<WorkerYield, 1> yields{{{0}}};
    f.cities.workers = [&](auto& city) {
        WorkerInputs inputs{city.key, plots, yields};
        inputs.food_surplus_q8 = [] { return 0; };
        f.defs.yields = {{PlotYield::food}};
        f.defs.terrain_changes = {{100, {PlotYield::food, 1}}};
        f.yields.players.slots[0] = {0, &f.viewer};
        inputs.yield_rules = &f.yields;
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
