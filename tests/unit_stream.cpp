#include "c6/unit_stream.hpp"

#include "c6/message_stream.hpp"
#include "unit_owner_fixture.hpp"

#include <iostream>
#include <sstream>

namespace {
using namespace owner_tests;
using Stream = init::UnitStream;
using Record = Stream::Record;
using namespace c6::message_stream;

template<class T = Id>
T next(std::istream& in) {
    T value;
    Read(in, value);
    return value;
}

void put(std::ostream& out, const auto&... values) {
    (Write(out, values), ...);
}

struct World : Fixture {
    init::UnitStreamTypes types{
        .abilities = {0x81000001, 0x81000002}, .terrain = {4001, 4002},
        .features = {5001}, .person_classes = {6001, 6002}, .promotion_classes = {7001, 7002},
        .promotions = {8001, 8002, 8003}, .individuals = {9001}, .religions = {10001},
        .buildings = {11001}, .heroes = {12001}, .citizen_names = {"first", "second"}};
    unit_operations::Definitions definitions{{{ops::move_to_hash}, {ops::skip_hash}}};
    unit_operations::Registry registry{definitions};
    Stream codec{grants, registry, types};
    std::vector<Record> writes, reads;

    World() {
        grants.operation_definitions = &definitions;
        grants.operation_overrides = {{ops::skip_hash, true}};
        grants.terrain_count = types.terrain.size();
        grants.feature_count = types.features.size();
        grants.person_class_count = types.person_classes.size();
        grants.abilities.resize(types.abilities.size());
        grants.experience = [&](Unit& u) -> UnitExperience& { return xp(u); };
        codec.experience = [&](const Unit& u) -> const UnitExperience& {
            return experience.at(grants.players.at(u.owner).FindByID(u.id));
        };
        codec.write_record = [&](Record record, auto& out, const auto&, const auto&) {
            writes.push_back(record);
            Write(out, Id(record) + 100);
        };
        codec.read_record = [&](Record record, auto& in, auto& u, auto&) {
            reads.push_back(record);
            check(next(in) == Id(record) + 100, "nested record order");
            if (record == Record::properties) u.properties[0xa281ca07].Set(-5);
        };
        check(ops::MoveTo::Register(registry), "move registration");
        check(registry.Register(std::make_unique<ops::BaseHandler>(ops::skip_hash)), "skip registration");
    }

    Unit& create() {
        auto& player = grants.State(1);
        auto& unit = *player.CreateAt(0x60001);
        grants.ResetUnit(unit);
        return unit;
    }
};

void check_modifiers() {
    Fixture f;
    auto& u = *f.grants.State(0).CreateAt(7);
    auto& v = *f.grants.State(1).CreateAt(8);
    movement::Unit m, n;
    u.health.healing = {-1, 2, 5};
    u.health.religious_healing = {-3, -5, 9};
    m.can_heal_after_action = u.religious_heal_after_action = true;
    m.modifiers.extra_moves = 3;
    m.modifiers.clear_terrain_bonus = -1;
    m.modifiers.friendly_bonus = 4;
    m.modifiers.enemy_bonus = -4;
    m.modifiers.can_paradrop = true;
    m.modifiers.jump_range = 12;
    m.enter_foreign = m.ignore_cliffs = m.escort_mobility = true;
    u.sight = 3;
    u.vision.see_hidden = 5;
    u.range = 6;
    unit_sight::PlotEntry plot{0xf1234567, -2}, restored{0, 0};
    std::stringstream data;
    Stream::WriteHealth(data, u, m);
    Stream::WriteReligiousHealth(data, u);
    Stream::WriteMovement(data, m);
    Stream::WriteSight(data, u);
    Stream::WriteRange(data, u);
    Stream::WritePlot(data, plot);
    check(data.str().size() == 17 + 17 + 30 + 12 + 8 + 8, "component sizes");
    Stream::ReadHealth(data, v, n);
    Stream::ReadReligiousHealth(data, v);
    Stream::ReadMovement(data, n);
    Stream::ReadSight(data, v);
    Stream::ReadRange(data, v);
    Stream::ReadPlot(data, restored);
    check(v.health.healing == u.health.healing && v.health.religious_healing == u.health.religious_healing &&
          v.religious_heal_after_action && n.can_heal_after_action, "healing modifiers");
    check(n.modifiers.extra_moves == 3 && n.modifiers.clear_terrain_bonus == -1 &&
          n.enter_foreign && n.ignore_cliffs && !n.ignore_rivers && !n.ignore_shores && n.escort_mobility &&
          n.modifiers.friendly_bonus == 4 && n.modifiers.enemy_bonus == -4 &&
          n.modifiers.can_paradrop && n.modifiers.jump_range == 12, "movement modifiers");
    check(v.sight == 3 && v.vision.see_hidden == 5 && v.range == 6 && restored == plot &&
          data.peek() == EOF, "sight and range");

    std::stringstream old;
    put(old, 1, 1, 2, 3, 0, 3, 2, 1, 2, 4, 9, true, false, true);
    Stream::ReadHealth(old, v, n);
    Stream::ReadReligiousHealth(old, v);
    Stream::ReadMovement(old, n);
    check(!n.can_heal_after_action && !v.religious_heal_after_action && !n.enter_foreign &&
          n.ignore_rivers && !n.ignore_cliffs && n.ignore_shores && !n.escort_mobility &&
          !n.modifiers.friendly_bonus && !n.modifiers.enemy_bonus && !n.modifiers.can_paradrop &&
          !n.modifiers.jump_range && old.peek() == EOF, "historical modifier defaults");
}

void progression() {
    World f, g;
    auto& a = f.create();
    auto& b = g.create();
    auto& xp = f.xp(a);
    xp.points = 31;
    xp.level = 3;
    xp.no_finish_moves = 4;
    xp.attacking_q8 = -7;
    xp.can_promote = xp.at_threshold = xp.notify_needed = true;
    a.stored_promotions = 2;
    a.promotions = {0, 2};
    a.citizen_name = 1;
    a.great_person_individual = 0;
    a.great_person_class = 1;
    a.great_person_charges = 7;
    auto& m = f.moving(a);
    m.religious_strength = 34;
    m.religion = 0;
    a.religion.ChangeSpreadCharges(5, f);
    a.religion.ChangeReligiousHealCharges(-3, f);
    a.religion.ChangeNWDeferredCharges(2);
    a.religion.SetInitiationYield(8);
    a.religion.ChangeInitiationYieldPopulation(9, 11);
    a.religion.AddLandVictorySpread();
    a.religion.SetRelicUponDeath(4);
    std::stringstream data;
    f.codec.WriteExperience(data, xp);
    f.codec.WritePerson(data, a);
    Stream::WritePopulation(data, {10, -5});
    f.codec.WriteReligion(data, a, m);
    auto& restored = g.xp(b);
    g.codec.ReadExperience(data, restored);
    g.codec.ReadPerson(data, b);
    religious_units::InitiationYieldPopulation entry;
    Stream::ReadPopulation(data, entry);
    g.codec.ReadReligion(data, b, g.moving(b));
    check(restored.points == 31 && restored.level == 3 && restored.no_finish_moves == 4 &&
          restored.attacking_q8 == -7 && restored.can_promote && restored.at_threshold &&
          restored.notify_needed && b.promotions == a.promotions && b.stored_promotions == 2 &&
          b.citizen_name == 1 && b.veteran_name == "second", "experience and name");
    check(b.great_person_class == 1 && b.great_person_individual == 0 && b.great_person_charges == 7,
          "individual and class hashes");
    check(entry.yield == 10 && entry.amount == -5 && b.religion.GetInitiationYieldPopulation(9) == 11 &&
          b.religion.GetSpreadCharges() == 5 && b.religion.GetReligiousHealCharges() == -3 &&
          b.religion.GetNWDeferredCharges() == 2 && b.religion.GetInitiationYield() == 8 &&
          b.religion.IsLandVictorySpread() && b.religion.IsRelicUponDeath() == 4 &&
          g.moving(b).religion == 0 && g.moving(b).religious_strength == 34 && g.events.empty(),
          "religion restored without charge events");
    b.religion.ChangeSpreadCharges(-1, g);
    check(g.events.size() == 1 && data.peek() == EOF, "religion parent bound");

    std::stringstream legacy;
    put(legacy, 1, false, 9, 1, 200, 3u, 8001u, false, 99999u, true, 8001u, true);
    put(legacy, 1, 42, 11111u, 6, 0, -1, 0, 12, 3, false, true);
    g.codec.ReadExperience(legacy, restored);
    g.codec.ReadReligion(legacy, b, g.moving(b));
    check(restored.points == 9 && !restored.at_threshold && !restored.attacking_q8 &&
          !restored.notify_needed && !restored.no_finish_moves && b.citizen_name == -1 &&
          b.promotions == a.promotions, "legacy defaults, duplicate and absent promotion");
    check(g.moving(b).religion == -1 && b.religion.GetSpreadCharges() == 6 &&
          !b.religion.GetReligiousHealCharges() && b.religion.IsNoForeignSpread() &&
          b.religion.IsRelicUponDeath() == -1 && legacy.peek() == EOF, "old religion");
    f.unchanged_rng();
    g.unchanged_rng();
}

void ownership() {
    World f;
    auto& a = *f.grants.State(0).CreateAt(2);
    auto& b = *f.grants.State(1).CreateAt(3);
    a.trade.origin = {1, 7};
    a.trade.destination = {0, 9};
    a.trade.plunder_immunity = {2, 3, -4, 5, 6};
    a.archaeology = {2, 99, 0, 34, 18, true, true};
    a.hero_class = 0;
    a.hero_origin = {1, 2, 0x12345678};
    std::stringstream data;
    Stream::WriteTrade(data, a.trade);
    f.codec.WriteArchaeology(data, a);
    f.codec.WriteHero(data, a);
    check(data.str().size() == 40 + 22 + 16, "ownership record sizes");
    int subscribed = 0;
    f.codec.subscribe_home = [&](auto& u) {
        check(u.archaeology.home_city == 99 && u.archaeology.choosing, "subscription order");
        ++subscribed;
    };
    Stream::ReadTrade(data, b.trade);
    f.codec.ReadArchaeology(data, b);
    f.codec.ReadHero(data, b);
    check(b.trade.origin == a.trade.origin && b.trade.destination == a.trade.destination &&
          b.trade.plunder_immunity == a.trade.plunder_immunity && b.trade.key.owner == 1,
          "trade retains parent");
    check(b.archaeology.unit == 3 && b.archaeology.home_building == 0 && b.archaeology.work == 18 &&
          b.archaeology.can_extract_sea && b.archaeology.artifact == 34 && subscribed == 1,
          "archaeology restoration");
    check(b.hero_class == 0 && b.hero_origin.GetBits() == a.hero_origin.GetBits() &&
          b.health.hero && data.peek() == EOF, "hero owner and class");

    std::stringstream old;
    put(old, 1, a.hero_origin, a.hero_origin, 3, init::none, init::none, 4, 313, 10, false, false,
        1, init::none, 1, 2, 3, 3, 12001u, 4, 5, a.hero_origin);
    Stream::ReadTrade(old, b.trade);
    f.codec.ReadArchaeology(old, b);
    f.codec.ReadHero(old, b);
    check(b.archaeology.work == 10 && subscribed == 1 && b.hero_class == -1 &&
          b.trade.plunder_immunity[4] == 6, "removed owner and obsolete hero fields");
    f.codec.ReadHero(old, b);
    check(b.hero_class == 0 && old.peek() == EOF, "version three hero origin");

    movement::Unit m;
    b.type = Id(f.grants.types[1].hash);
    f.grants.types[1].domain = 0x5397d46f;
    f.codec.InitializePostLoad(b, m);
    check(b.type == 1 && m.domain == 1, "post-load resolves type before domain");
}

void live_stream() {
    World source, target;
    auto& a = source.create();
    auto& m = source.moving(a);
    auto& b = target.create();
    auto& n = target.moving(b);
    auto& player = target.grants.players.at(1);
    auto& group = *player.movement.formations.CreateAt(0x50004);
    group.id = 0x50004;
    m.formation = group.id;
    a.type = warrior;
    a.controller = 0xf0123456;
    a.goal = {3, 6};
    a.operations.location = {4, 8};
    a.operations.delayed_death = a.processed_turn = true;
    a.operations.timer = 7;
    a.operations.automation = -17;
    a.operations.fortify_turns = 4;
    a.operations.needs_movement_completion = true;
    a.build_charges = 2;
    a.park_charges = 3;
    a.action_charges = 4;
    a.disaster_charges = 5;
    a.air_slot_modifier = -6;
    a.health.damage = 11;
    a.health.strength_per_era = -19;
    a.levied = true;
    a.vision.plots = {{7, 0}, {5, 1}};
    a.military_formation = 2;
    a.veteran.abilities = {2, 7};
    a.points_per_strength = {-2, 8};
    a.bypass_classes = {{0x80000000, 2}, {9, 254}};
    a.bypass_order = {0x80000000, 9};
    a.wall_attack_classes = {{5, 3}};
    m.original_owner = 0;
    m.remaining_q8 = 391;
    m.attacks_remaining = 3;
    m.activity = ops::operation;
    m.move_after_attacking = -8;
    m.eligible_to_heal = m.needs_attention = true;
    m.ignore_terrain[1] = m.ignore_feature[0] = true;
    TurnUnit turn{m, a.health, a.operations}, load{n, b.health, b.operations};
    UnitMaintenance upkeep{turn, true, true, true}, restored{load};
    source.codec.maintenance = [&](auto&) { return &upkeep; };
    target.codec.maintenance = [&](auto&) { return &restored; };
    auto params = std::make_shared<unit_operations::SingleLocation>();
    params->target = {7, 8};
    params->modifiers = 13;
    a.operations.queue.emplace_back(ops::Operation{0, -1, params, 77}, 9, ops::awake, -1);
    a.operations.queue.emplace_back(1, 11, ops::hold, 3);
    a.disabled_operations->SetOperationDisabled(1, false);
    a.disabled_operations->SetOperationDisabled(0, true);
    b.ai_planner = &group;
    bool reset = false, registered = false;
    target.grants.component = [&](auto step, auto& u) {
        check(step == init::UnitComponent::reset && u.type == -1, "reset before ID and type");
        reset = true;
    };
    target.codec.archive_changed = [&](auto& u) {
        check(!u.ai_planner && u.archive_id == unit_lifetime::GetComponentID(u).GetBits() &&
              n.domain == -1 && u.properties.contains(0xa281ca07), "archive before domain post-load");
        registered = true;
    };
    std::stringstream data;
    source.codec.Write(data, a, m);
    const std::vector order{Record::combat, Record::rock_band, Record::espionage,
                            Record::attributes, Record::properties};
    check(source.writes == order && data.str().size() > 400, "writer boundaries");
    const auto original = data.str();
    put(data, 0x12345678);
    target.codec.Read(data, b, n);
    check(next(data) == 0x12345678 && reset && registered && target.reads == order, "load order and alignment");
    check(b.type == warrior && n.type == warrior && n.owner == 1 && n.original_owner == 0 &&
          b.levied && n.movement_owner == &player && player.movement.GetFormation(b.id) == &group &&
          b.GetLocation() == PlotCoord{4, 8} && b.controller == a.controller && b.goal == a.goal &&
          b.health.formation == combat::MilitaryFormation::army && n.GetMaxMoves() == 2,
          "owner, definition, formation and location");
    check(b.HasProcessedTurn() && b.operations.IsDelayedDeath() && b.health.delayed_death &&
          b.operations.GetOperationTimer() == 7 && b.operations.fortify_turns == 4 &&
          b.operations.needs_movement_completion && b.health.damage == 11 && n.attacks_remaining == 3 &&
          n.remaining_q8 == 391 && n.move_after_attacking == -8 && n.eligible_to_heal &&
          n.movement_plot == -5 && n.needs_attention && b.health.strength_per_era == -19,
          "turn state and signed movement");
    check(b.build_charges == 2 && b.park_charges == 3 && b.action_charges == 4 &&
          b.disaster_charges == 5 && b.air_slot_modifier == -6 && b.vision.plots == a.vision.plots &&
          restored.ignore && restored.hidden_visibility && restored.hidden_visibility_forfeited &&
          !n.hidden_visibility, "charges, sight and resource maintenance");
    check(b.veteran.abilities == a.veteran.abilities && n.ignore_terrain[1] && n.ignore_feature[0] &&
          b.points_per_strength == a.points_per_strength && b.bypass_order == a.bypass_order &&
          b.bypass_classes == a.bypass_classes && b.wall_attack_classes == a.wall_attack_classes,
          "typed definition arrays and unordered class keys");
    const auto& queue = b.GetOperationQueue();
    check(queue.size() == 2 && queue.front().parameters->target == PlotCoord{7, 8} &&
          queue.front().parameters->modifiers == 13 && queue.front().flags == 77 &&
          queue.back().previous_automation == 3 && b.disabled_operations->IsOperationDisabled(0) &&
          !b.disabled_operations->IsOperationDisabled(1), "queue and overrides");
    std::ostringstream saved;
    target.codec.Write(saved, b, n);
    check(saved.str() == original, "live reserialization");
    source.unchanged_rng();
    target.unchanged_rng();

    auto legacy = original;
    legacy[0] = 27;
    legacy.replace(136, 4, 1, '\1');
    std::istringstream old(legacy);
    World previous;
    auto& u = previous.create();
    auto& mover = previous.moving(u);
    previous.codec.Read(old, u, mover);
    check(old.peek() == EOF && mover.move_after_attacking == 1 && !mover.formation &&
          u.unresolved_formation == group.id, "legacy boolean and absent formation");

    target.grants.component = {};
    for (auto offset : {4, 40}) {
        auto changed = original;
        changed[offset] ^= 1;
        std::istringstream bad(changed);
        bool failed = false;
        try { target.codec.Read(bad, b, n); } catch (const std::invalid_argument&) { failed = true; }
        check(failed && b.owner == 1 && b.id == 0x60001, "mismatched roster slot");
    }
    std::istringstream truncated(original.substr(0, original.size() - 1));
    registered = false;
    bool failed = false;
    try { target.codec.Read(truncated, b, n); } catch (const std::runtime_error&) { failed = true; }
    check(failed && !registered, "truncated load stops before registration");
}

void old_units() {
    // Exercise both sides of the pre-v13 ability and pre-v21 class conversions
    // independently of the current writer. Nested versions have their own gates.
    for (const Id version : {1, 19}) {
        World f;
        auto& u = f.create();
        auto& m = f.moving(u);
        f.grants.types[warrior].zoc = true;
        std::stringstream data;
        put(data, version, u.id, f.grants.types[warrior].hash, -1, init::none,
            init::invalid, center, -1, u.owner, 0);
        if (version == 19) put(data, false);
        put(data, init::none, 0, -1, ops::awake, 2, 1, 0, 257);
        if (version == 19) put(data, 4);
        put(data, 0, 3);
        if (version == 19) put(data, 5, -6, true);
        put(data, -1);
        if (version == 19) put(data, 63);
        put(data, false, false, false, true, false, false, true);
        if (version == 19) put(data, true);
        put(data, false, true);
        if (version == 19) put(data, false);
        put(data, true);
        if (version == 19) put(data, true);
        put(data, false);
        if (version == 19) put(data, true, true);
        Stream::WriteHealth(data, u, m);
        if (version == 19) Stream::WriteReligiousHealth(data, u);
        put(data, 100);
        Stream::WriteMovement(data, m);
        Stream::WriteSight(data, u);
        Stream::WriteRange(data, u);
        if (version == 19) put(data, 0u, 1u, f.types.abilities[1], 3);
        else put(data, 1u, f.types.abilities[0], true);
        put(data, 3u, 4002u, true, 7000u, true, 4002u, false);
        if (version == 19) {
            put(data, 0u, 0u, 0u);
            put(data, 2u, 7001u, 8, 7002u, -1, 1u, 7002u, 5);
        }
        f.codec.WriteExperience(data, f.xp(u));
        f.codec.WritePerson(data, u);
        f.codec.WriteReligion(data, u, m);
        if (version == 19) put(data, 101);
        Stream::WriteTrade(data, u.trade);
        if (version == 19) {
            f.codec.WriteArchaeology(data, u);
            put(data, 102);
        }
        put(data, 103, 1, 0u, 104);
        f.codec.Read(data, u, m);
        check(data.peek() == EOF && m.remaining_q8 == 257 && u.build_charges == 3 &&
              !m.invalid_terrain[0] && !m.invalid_terrain[1] &&
              u.disabled_operations->IsOperationDisabled(1), "old unit defaults and array handling");
        if (version == 1) {
            check(u.levied && u.zoc && m.attacks_remaining == 1 && m.hidden_visibility &&
                  u.veteran.abilities == std::vector<Id>{1, 0} &&
                  f.reads == std::vector{Record::combat, Record::attributes, Record::properties},
                  "implicit levy, default ZOC, boolean abilities and absent components");
        } else {
            check(!u.levied && !u.zoc && m.attacks_remaining == 4 && !m.hidden_visibility &&
                  u.park_charges == 5 && u.dominant_on_conquer && u.barbarian_target == 63 &&
                  u.veteran.abilities == std::vector<Id>{0, 3} && u.bypass_classes.size() == 1 &&
                  u.bypass_classes.at(7001) == 1 && u.wall_attack_classes.at(7002) == 1,
                  "historical promotion class arrays convert positive counts once");
        }
    }
}

void scalar_properties() {
    World f;
    auto& u = f.create();
    auto& m = f.moving(u);
    m.movement_plot = 16;
    u.properties[0xa281ca07].Set(3);
    u.levy_start = 42;
    u.properties[4] = {3, 0x81234567};
    std::stringstream data;
    Stream::WriteScalarProperties(data, u, m);
    u.properties.clear();
    Stream::ReadScalarProperties(data, u);
    check(u.properties.at(4).bits == 0x81234567 && u.properties.at(0xa281ca07).AsInt() == 16 &&
          u.properties.at(0xa61b2d8c).AsInt() == 42 && data.peek() == EOF, "live unit properties");
    std::stringstream named;
    put(named, 0x80000001u, 1, 2, std::uint16_t{1});
    bool failed = false;
    try { Stream::ReadScalarProperties(named, u); } catch (const std::invalid_argument&) { failed = true; }
    check(failed, "nonempty key names require the host");
}

void captured() {
    auto& in = std::cin;
    auto owner = next(in);
    auto id = next<Hash>(in);
    auto index = next(in);
    auto hash = next<Hash>(in);
    auto domain = next(in);
    auto formation = next<Hash>(in);
    auto moves = next(in);
    auto charges = next(in);
    auto queued = next<Hash>(in);
    auto movement_property = next<Hash>(in);
    auto rows = [&]() {
        std::vector<Hash> result;
        for (auto n = next<Hash>(in); n; --n) result.push_back(next<Hash>(in));
        return result;
    };
    init::UnitStreamTypes types;
    types.abilities = rows();
    types.terrain = rows();
    types.features = rows();
    types.person_classes = rows();
    types.promotions = rows();
    std::vector<unit_operations::Definition> entries;
    for (auto h : rows()) entries.push_back({h});
    unit_operations::Definitions definitions{entries};
    unit_operations::Registry registry{definitions};
    for (auto entry : entries) {
        if (entry.hash == ops::move_to_hash) ops::MoveTo::Register(registry);
        else registry.Register(std::make_unique<ops::BaseHandler>(entry.hash));
    }

    Fixture f;
    auto& grants = f.grants;
    grants.operation_definitions = &definitions;
    grants.types.resize(index + 1);
    grants.types[index].hash = hash;
    grants.types[index].domain = domain;
    grants.terrain_count = types.terrain.size();
    grants.feature_count = types.features.size();
    grants.person_class_count = types.person_classes.size();
    grants.abilities.resize(types.abilities.size());
    grants.experience = [&](Unit& unit) -> UnitExperience& { return f.xp(unit); };
    auto& player = grants.State(owner);
    auto& u = *player.CreateAt(id);
    auto& m = f.moving(u);
    if (formation != init::none) player.movement.formations.CreateAt(formation)->id = formation;
    Stream codec{grants, registry, types};
    codec.experience = [&](const Unit&) -> const UnitExperience& { return f.xp(u); };
    std::array<std::pair<Id, Id>, 4> external{};
    for (auto& [start, count] : external) {
        start = next(in);
        count = next(in);
    }
    std::istringstream body(std::string(std::istreambuf_iterator<char>{in}, {}));
    std::ostringstream result;
    codec.read_record = [&](Record record, auto& data, auto&, auto&) {
        if (record == Record::properties) return Stream::ReadScalarProperties(data, u);
        const auto [start, count] = external.at(std::size_t(record));
        check(data.tellg() == start, "external reader offset");
        data.ignore(count);
    };
    Id excluded = 0;
    codec.write_record = [&](Record record, auto&, const auto&, const auto&) {
        if (record == Record::properties) return Stream::WriteScalarProperties(result, u, m);
        const auto [start, count] = external.at(std::size_t(record));
        check(result.tellp() == start - excluded, "external writer offset");
        excluded += count;
    };
    codec.Read(body, u, m);
    check(body.peek() == EOF && m.owner == owner && u.type == index && m.domain == domain &&
          m.formation.value_or(init::none) == formation && m.remaining_q8 == moves &&
          u.build_charges == charges && u.operations.queue.size() == queued, "archived unit fields");
    check(m.movement_plot == (movement_property ? std::optional<Id>{-1} : std::nullopt),
          "archived movement property");
    codec.Write(result, u, m);
    std::cout << result.str();
    f.unchanged_rng();
}
} // namespace

int main(int argc, char** argv) {
    try {
        if (argc == 2 && std::string_view(argv[1]) == "--captured") captured();
        else {
            check_modifiers();
            progression();
            ownership();
            live_stream();
            old_units();
            scalar_properties();
        }
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
