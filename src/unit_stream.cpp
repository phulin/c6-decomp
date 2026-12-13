#include "c6/unit_stream.hpp"
#include "c6/roster_lifetime.hpp"

#include "c6/city_operation_requests.hpp"
#include "c6/espionage.hpp"
#include "c6/message_stream.hpp"
#include "c6/promotions.hpp"
#include "c6/string_stream.hpp"
#include "c6/training.hpp"
#include "c6/unit_activation.hpp"
#include "c6/unit_lifetime.hpp"

#include <algorithm>
#include <stdexcept>

namespace c6::initialization {
namespace {
namespace wire = message_stream;
using Unit = StartingUnit;
using Moving = movement::Unit;
using Rows = std::span<const Hash>;

void put(std::ostream& out, const auto&... fields) {
    (wire::Write(out, fields), ...);
}

void get(std::istream& in, auto&... fields) {
    (wire::Read(in, fields), ...);
}

template<class T>
T take(std::istream& in) {
    T value;
    get(in, value);
    return value;
}

template<class T>
void versioned(std::istream& in, Id version, Id first, T& field, T fallback = {}) {
    if (version >= first) get(in, field);
    else field = fallback;
}

Id index_of(Rows rows, Hash key) {
    if (key < rows.size()) return Id(key);
    if (key == none) return -1;
    auto found = std::ranges::find(rows, key);
    return found == rows.end() ? -1 : Id(found - rows.begin());
}

Hash hash_of(Rows rows, Id value) {
    if (Hash(value) < rows.size()) return rows[value];
    return index_of(rows, Hash(value)) < 0 ? none : Hash(value);
}

std::vector<Hash> unit_hashes(const StartingGrants& grants) {
    std::vector<Hash> hashes;
    for (const auto& row : grants.types) hashes.push_back(row.hash);
    return hashes;
}

void put_array(std::ostream& out, Rows rows, const auto& values) {
    if (rows.size() != values.size()) throw std::invalid_argument("unit definition count mismatch");
    put(out, Hash(rows.size()));
    for (Hash i = 0; i < rows.size(); ++i) put(out, rows[i], values[i]);
}

template<class T>
void get_array(std::istream& in, Rows rows, std::vector<T>& values) {
    values.resize(rows.size());
    for (auto count = take<Hash>(in); count; --count) {
        const auto index = index_of(rows, take<Hash>(in));
        const auto value = take<T>(in);
        if (index >= 0) values[index] = value;
    }
}

using ClassTable = std::map<Hash, std::uint8_t>;

void put_classes(std::ostream& out, const ClassTable& table, const std::vector<Hash>& order) {
    put(out, Hash(table.size()));
    // Preserve the observed iterator order. Newly inserted keys have no
    // native iteration history in this simulator.
    for (auto key : order) {
        if (auto it = table.find(key); it != table.end()) put(out, key, it->second);
    }
    for (auto [key, value] : table) {
        if (std::ranges::find(order, key) == order.end()) put(out, key, value);
    }
}

void get_classes(std::istream& in, ClassTable& table, std::vector<Hash>& order) {
    for (auto count = take<Hash>(in); count; --count) {
        auto key = take<Hash>(in);
        if (!table.contains(key)) order.push_back(key);
        table[key] = take<std::uint8_t>(in);
    }
}

} // namespace

// The host writes option 1 with an attached manager. Unit-specific values
// can have changed through a live view since this map was last read.
void UnitStream::WriteScalarProperties(std::ostream& out, const Unit& u, const Moving& m) {
    auto values = u.properties;
    const auto merge = [&](Hash key, std::optional<Id> value) {
        if (value) values[key].Set(*value);
    };
    merge(0xa281ca07, m.movement_plot);
    merge(0xb16c65f9, u.lifespan);
    merge(0xa61b2d8c, u.levy_start);
    merge(0x22d3a66a, u.levy_duration);
    if (!values.empty()) put(out, 0x80000001u);
    put(out, Hash(values.size()));
    for (const auto& [key, value] : values) {
        if ((value.type != 2 && value.type != 3) || value.flags || value.entries)
            throw std::invalid_argument("unsupported unit property");
        put(out, key, std::uint16_t{}, value.type, std::uint16_t{}, 0u, 0u, Hash(value.bits));
    }
}

void UnitStream::ReadScalarProperties(std::istream& in, Unit& u) {
    const auto header = take<Hash>(in);
    const bool named = header == 0x80000001u;
    if (!named && (header >> 31)) throw std::invalid_argument("unsupported unit property header");
    auto count = named ? take<Hash>(in) : header;
    u.properties.clear();
    for (; count; --count) {
        const auto key = take<Hash>(in);
        if (named && take<std::uint16_t>(in)) throw std::invalid_argument("named unit property");
        const auto type = take<std::uint16_t>(in);
        if ((type != 2 && type != 3) || take<std::uint16_t>(in) || take<Hash>(in) || take<Hash>(in))
            throw std::invalid_argument("unsupported unit property");
        u.properties[key] = {type, take<Hash>(in)};
    }
}

// Linux XP2 RVA 0x2c241d0
void UnitStream::WriteHealth(std::ostream& out, const Unit& u, const Moving& m) {
    const auto& h = u.health.healing;
    put(out, Id{2}, h.enemy, h.neutral, h.friendly, m.can_heal_after_action);
}

// Linux XP2 RVA 0x2c24230
void UnitStream::ReadHealth(std::istream& in, Unit& u, Moving& m) {
    auto& h = u.health.healing;
    const auto version = take<Id>(in);
    get(in, h.enemy, h.neutral, h.friendly);
    versioned(in, version, 2, m.can_heal_after_action);
}

// Linux XP2 RVA 0x2c242a0
void UnitStream::WriteReligiousHealth(std::ostream& out, const Unit& u) {
    const auto& h = u.health.religious_healing;
    put(out, Id{1}, h.enemy, h.neutral, h.friendly, u.religious_heal_after_action);
}

// Linux XP2 RVA 0x2c24300
void UnitStream::ReadReligiousHealth(std::istream& in, Unit& u) {
    auto& h = u.health.religious_healing;
    const auto version = take<Id>(in);
    get(in, h.enemy, h.neutral, h.friendly);
    versioned(in, version, 1, u.religious_heal_after_action);
}

// Linux XP2 RVA 0x2c24bd0
void UnitStream::WriteMovement(std::ostream& out, const Moving& m) {
    const auto& b = m.modifiers;
    put(out, Id{8}, b.extra_moves, b.clear_terrain_bonus, m.enter_foreign, m.ignore_rivers,
        m.ignore_cliffs, m.ignore_shores, m.escort_mobility, b.friendly_bonus, b.enemy_bonus,
        b.can_paradrop, b.jump_range);
}

// Linux XP2 RVA 0x2c24c80
void UnitStream::ReadMovement(std::istream& in, Moving& m) {
    auto& b = m.modifiers;
    const auto version = take<Id>(in);
    get(in, b.extra_moves, b.clear_terrain_bonus);
    versioned(in, version, 3, m.enter_foreign);
    versioned(in, version, 2, m.ignore_rivers);
    versioned(in, version, 2, m.ignore_cliffs);
    versioned(in, version, 2, m.ignore_shores);
    versioned(in, version, 4, m.escort_mobility);
    versioned(in, version, 5, b.friendly_bonus);
    versioned(in, version, 8, b.enemy_bonus);
    versioned(in, version, 6, b.can_paradrop);
    versioned(in, version, 7, b.jump_range);
}

// Linux XP2 RVA 0x2c24e30
void UnitStream::WriteSight(std::ostream& out, const Unit& u) {
    put(out, Id{1}, u.sight, u.vision.see_hidden);
}

// Linux XP2 RVA 0x2c24e70
void UnitStream::ReadSight(std::istream& in, Unit& u) {
    (void)take<Id>(in);
    get(in, u.sight, u.vision.see_hidden);
}

// Linux XP2 RVA 0x2c24eb0
void UnitStream::WriteRange(std::ostream& out, const Unit& u) {
    put(out, Id{1}, u.range);
}

// Linux XP2 RVA 0x2c24ee0
void UnitStream::ReadRange(std::istream& in, Unit& u) {
    (void)take<Id>(in);
    get(in, u.range);
}

// Linux XP2 RVA 0x2c458e0
void UnitStream::WritePlot(std::ostream& out, const unit_sight::PlotEntry& plot) {
    put(out, plot.distance, plot.plot);
}

// Linux XP2 RVA 0x2c45910
void UnitStream::ReadPlot(std::istream& in, unit_sight::PlotEntry& plot) {
    get(in, plot.distance, plot.plot);
}

// Linux XP2 RVA 0x2c17db0
void UnitStream::WriteExperience(std::ostream& out, const UnitExperience& xp) const {
    const auto& u = xp.unit;
    put(out, Id{7}, xp.can_promote, xp.at_threshold, xp.points, xp.level,
        u.stored_promotions, xp.no_finish_moves, xp.general_q8);
    put(out, Hash(types.promotions.size()));
    for (Hash i = 0; i < types.promotions.size(); ++i)
        put(out, types.promotions[i], u.promotions.contains(Id(i)));
    wire::WriteString(out, u.citizen_name < 0 ? u.veteran_name : types.citizen_names.at(u.citizen_name));
    put(out, xp.notify_needed, xp.attacking_q8);
}

// Linux XP2 RVA 0x2c17e70
void UnitStream::ReadExperience(std::istream& in, UnitExperience& xp) const {
    auto& u = xp.unit;
    const auto version = take<Id>(in);
    get(in, xp.can_promote);
    versioned(in, version, 3, xp.at_threshold);
    get(in, xp.points, xp.level);
    versioned(in, version, 6, u.stored_promotions);
    versioned(in, version, 7, xp.no_finish_moves);
    get(in, xp.general_q8);
    for (auto count = take<Hash>(in); count; --count) {
        const auto index = index_of(types.promotions, take<Hash>(in));
        const auto earned = take<bool>(in);
        if (index < 0) continue;
        if (earned) u.promotions.insert(index);
        else u.promotions.erase(index);
    }
    if (version >= 2) wire::ReadString(in, u.veteran_name);
    else u.veteran_name.clear();
    const auto name = std::ranges::find(types.citizen_names, u.veteran_name);
    u.citizen_name = name == types.citizen_names.end() ? -1 : Id(name - types.citizen_names.begin());
    versioned(in, version, 4, xp.notify_needed);
    versioned(in, version, 5, xp.attacking_q8);
}

// Linux XP2 RVA 0x2c194b0
void UnitStream::WritePerson(std::ostream& out, const Unit& u) const {
    put(out, Id{1}, hash_of(types.individuals, u.great_person_individual),
        hash_of(types.person_classes, u.great_person_class), u.great_person_charges);
}

// Linux XP2 RVA 0x2c19500
void UnitStream::ReadPerson(std::istream& in, Unit& u) const {
    (void)take<Id>(in);
    u.great_person_individual = index_of(types.individuals, take<Hash>(in));
    u.great_person_class = index_of(types.person_classes, take<Hash>(in));
    get(in, u.great_person_charges);
}

// Linux XP2 RVA 0x2c43db0
void UnitStream::WritePopulation(std::ostream& out, const religious_units::InitiationYieldPopulation& entry) {
    put(out, Id{1}, entry.yield, entry.amount);
}

// Linux XP2 RVA 0x2c43df0
void UnitStream::ReadPopulation(std::istream& in, religious_units::InitiationYieldPopulation& entry) {
    (void)take<Id>(in);
    get(in, entry.yield, entry.amount);
}

// Linux XP2 RVA 0x2c43ad0
void UnitStream::WriteReligion(std::ostream& out, const Unit& u, const Moving& m) const {
    const auto& r = u.religion;
    put(out, Id{8}, m.religious_strength, hash_of(types.religions, m.religion), r.spread,
        r.heal, r.deferred, r.initiation_yield, r.initiation_amount, r.evict_percent,
        r.foreign_modifier, r.converts_barbarians, r.no_foreign, r.relic_flag, r.land_victory_flag,
        r.land_victory, r.improvement_faith, r.district_faith, Hash(r.population.size()));
    for (const auto& entry : r.population) WritePopulation(out, entry);
    put(out, r.relic_source);
}

// Linux XP2 RVA 0x2c43bd0
void UnitStream::ReadReligion(std::istream& in, Unit& u, Moving& m) const {
    auto& r = u.religion;
    const auto version = take<Id>(in);
    get(in, m.religious_strength);
    m.religion = index_of(types.religions, take<Hash>(in));
    get(in, r.spread);
    versioned(in, version, 3, r.heal);
    get(in, r.deferred, r.initiation_yield, r.initiation_amount, r.evict_percent,
        r.foreign_modifier, r.converts_barbarians, r.no_foreign);
    versioned(in, version, 2, r.relic_flag);
    versioned(in, version, 4, r.land_victory_flag);
    versioned(in, version, 7, r.land_victory);
    versioned(in, version, 5, r.improvement_faith);
    versioned(in, version, 5, r.district_faith);
    if (version >= 6) {
        r.population.clear();
        for (auto count = take<Hash>(in); count; --count) ReadPopulation(in, r.population.emplace_back());
    }
    versioned(in, version, 8, r.relic_source, Id{-1});
    r.parent = religious_units::UnitReligion::Parent{u.owner, u.id};
}

// Linux XP2 RVA 0x2c48500
void UnitStream::WriteTrade(std::ostream& out, const trade::Unit& t) {
    put(out, Id{2});
    for (auto city : {t.origin, t.destination})
        put(out, NotificationTarget{std::int16_t(city.owner), 2, city.id});
    for (auto amount : t.plunder_immunity) put(out, amount);
}

// Linux XP2 RVA 0x2c48550
void UnitStream::ReadTrade(std::istream& in, trade::Unit& t) {
    const auto version = take<Id>(in);
    for (auto* city : {&t.origin, &t.destination}) {
        const auto key = take<NotificationTarget>(in);
        if (key.type != 2) throw std::invalid_argument("expected a city component");
        *city = {key.owner, key.id};
    }
    if (version >= 2) for (auto& amount : t.plunder_immunity) get(in, amount);
}

// Linux XP2 RVA 0x2c11e30
void UnitStream::WriteArchaeology(std::ostream& out, const Unit& u) const {
    const auto& a = u.archaeology;
    put(out, Id{4}, a.home_city);
    city_operations::Types<ProductionKind::building>{types.buildings}.Write(out, a.home_building);
    put(out, a.artifact, a.work, a.can_extract_sea, a.choosing);
}

// Linux XP2 RVA 0x2c11ea0
void UnitStream::ReadArchaeology(std::istream& in, Unit& u) const {
    auto& a = u.archaeology;
    const auto version = take<Id>(in);
    get(in, a.home_city);
    a.home_building = city_operations::Types<ProductionKind::building>{types.buildings}.Read(in);
    get(in, a.artifact);
    if (version == 3) (void)take<Id>(in);
    versioned(in, version, 2, a.work, Id{-1});
    get(in, a.can_extract_sea);
    versioned(in, version, 3, a.choosing);
    if (a.home_city != none) subscribe_home(u);
}

// Linux XP2 RVA 0x2c1bb20
void UnitStream::WriteHero(std::ostream& out, const Unit& u) const {
    auto origin = u.hero_origin;
    if (origin.type == -1 && origin.id == none) origin.type = 2;
    put(out, Id{5}, hash_of(types.heroes, u.hero_class), origin);
}

// Linux XP2 RVA 0x2c1bb60
void UnitStream::ReadHero(std::istream& in, Unit& u) const {
    const auto version = take<Id>(in);
    u.hero_class = index_of(types.heroes, take<Hash>(in));
    if (version < 4) (void)take<Id>(in);
    if (version < 5) (void)take<Id>(in);
    if (version < 2) (void)take<Id>(in);
    if (version >= 3) get(in, u.hero_origin);
    u.health.hero = u.hero_class != -1;
}

// Linux XP2 RVA 0x2c12d00
void UnitStream::InitializePostLoad(Unit& u, Moving& m) const {
    u.InitializePostLoad(grants);
    u.InitializeDomain(grants, m);
}

namespace {

void write_disabled(std::ostream& out, const std::optional<unit_operations::Disabled>& blocked) {
    if (!blocked) {
        put(out, Hash{0});
        return;
    }
    const auto& definitions = blocked->definitions.get();
    put(out, definitions.size());
    for (Hash i = 0; i < definitions.size(); ++i)
        put(out, definitions.At(i)->GetTypeHash(), blocked->values.at(i));
}

void read_disabled(std::istream& in, std::optional<unit_operations::Disabled>& blocked) {
    for (auto count = take<Hash>(in); count; --count) {
        const auto hash = take<Hash>(in);
        const auto disabled = take<bool>(in);
        if (blocked) blocked->SetOperationDisabled(Id(hash), disabled);
    }
}

// Rebuild the local views that ordinarily borrow a definition or unit field.
// No gameplay setters, promotion grants, movement or sight reports run on load.
void refresh_views(StartingGrants& grants, Unit& u, Moving& m) {
    const auto* def = u.GetDefinition(grants);
    auto& player = grants.players.at(u.owner);
    m.type = u.type;
    m.movement_owner = &player;
    m.base_moves = def ? std::optional{def->base_moves} : std::nullopt;
    m.can_capture = def ? std::optional{def->capture} : std::nullopt;
    m.can_attack = def && def->attack;
    m.combat = u.health.combat = def ? def->combat : 0;
    m.ranged_combat = def ? def->ranged : 0;
    m.bombard_combat = def ? def->bombard : 0;
    m.layer = def ? def->layer : -1;
    m.formation_class = def ? Id(def->formation_class) : -1;
    m.tribe = u.barbarian_tribe;
    u.health.domain = m.domain;
    u.health.naval_domain = m.domain == 0;
    u.health.embarked = m.embarked;
    u.health.can_fight_embarked = m.fight_while_embarked;
    u.health.ignore_shores = m.ignore_shores;
    u.health.ignore_rivers = m.ignore_rivers;
    u.health.remaining_moves_q8 = m.remaining_q8;
    u.health.religious_strength = m.religious_strength;
    u.health.formation = u.military_formation == 1 ? combat::MilitaryFormation::corps
        : u.military_formation == 2 ? combat::MilitaryFormation::army : combat::MilitaryFormation::standard;
    player.RefreshFormationStrength(u);
    u.trade.formation = m.formation.has_value();
    u.trade.can_move = m.CanMove();
    auto property = [&](Hash key) -> std::optional<Id> {
        const auto it = u.properties.find(key);
        if (it == u.properties.end()) return std::nullopt;
        return it->second.AsInt();
    };
    u.lifespan = property(0xb16c65f9);
    u.levy_start = property(0xa61b2d8c);
    u.levy_duration = property(0x22d3a66a);
    m.movement_plot = property(0xa281ca07);
}
} // namespace

// Linux XP2 RVA 0x2c22d00
std::ostream& UnitStream::Write(std::ostream& out, const Unit& u, const Moving& m) const {
    const auto& ops = u.operations;
    put(out, Id{28}, u.id);
    const auto hashes = unit_hashes(grants);
    city_operations::Types<ProductionKind::unit>{hashes}.Write(out, u.type);
    put(out, u.ai_type, u.controller, u.goal, ops.location, u.direction, u.owner, m.original_owner,
        u.levied, m.formation.value_or(u.unresolved_formation.value_or(none)), u.military_formation,
        ops.automation, m.activity, u.health.damage, ops.fortify_turns, u.veteran.discount,
        m.remaining_q8, m.attacks_remaining, ops.timer, u.build_charges, u.park_charges,
        u.action_charges, u.air_slot_modifier, u.dominant_on_conquer, u.barbarian_tribe,
        u.barbarian_target, u.disaster_charges, u.health.strength_per_era, m.embarked,
        ops.delayed_death, m.immobile, u.processed_turn, ops.needs_movement_completion, m.eligible_to_heal);
    const auto* upkeep = maintenance ? maintenance(u) : nullptr;
    const bool hidden = u.hidden_visibility_forfeited ? u.hidden_before_forfeit : m.hidden_visibility;
    put(out, upkeep ? upkeep->hidden_visibility : hidden,
        upkeep ? upkeep->hidden_visibility_forfeited : u.hidden_visibility_forfeited,
        m.ignore_terrain_cost, m.ignores_zoc, u.zoc, u.vision.through_features,
        u.vision.through_terrain, u.attack_after_moving, m.move_after_attacking,
        m.needs_attention, upkeep ? upkeep->ignore : u.ignore_resource_maintenance);
    WriteHealth(out, u, m);
    WriteReligiousHealth(out, u);
    write_record(Record::combat, out, u, m);
    WriteMovement(out, m);
    WriteSight(out, u);
    WriteRange(out, u);
    put(out, Hash(u.vision.plots.size()));
    for (const auto& plot : u.vision.plots) WritePlot(out, plot);

    put_array(out, types.abilities, u.veteran.abilities);
    put_array(out, types.terrain, m.invalid_terrain);
    put_array(out, types.terrain, m.ignore_terrain);
    put_array(out, types.features, m.ignore_feature);
    put_array(out, types.person_classes, u.points_per_kill);
    put_array(out, types.person_classes, u.points_per_strength);
    put_classes(out, u.bypass_classes, u.bypass_order);
    put_classes(out, u.wall_attack_classes, u.wall_attack_order);
    WriteExperience(out, experience(u));
    WritePerson(out, u);
    WriteReligion(out, u, m);
    write_record(Record::rock_band, out, u, m);
    WriteTrade(out, u.trade);
    WriteArchaeology(out, u);
    write_record(Record::espionage, out, u, m);
    write_record(Record::attributes, out, u, m);
    unit_operations::Codec{registry}.WriteQueue(out, ops.queue);
    write_disabled(out, u.disabled_operations);
    WriteHero(out, u);
    write_record(Record::properties, out, u, m);
    return out;
}

// Linux XP2 RVA 0x2c231f0
std::istream& UnitStream::Read(std::istream& in, Unit& u, Moving& m) const {
    const auto version = take<Id>(in);
    auto& player = grants.players.at(u.owner);
    if (&player.movement.units.at(u.id) != &m)
        throw std::invalid_argument("unit and movement slots differ");
    grants.ResetUnit(u);
    if (take<Hash>(in) != u.id) throw std::invalid_argument("unit ID differs from roster slot");
    return read_body(in, version, u, m);
}

void UnitStream::ReadSlot(std::istream& in, GrantPlayer& owner, Hash slot) const {
    auto& u = *owner.AddUnitSlotAt(slot);
    const auto version = take<Id>(in);
    grants.ResetUnit(u);
    const auto id = take<Hash>(in);
    if ((id & 0xffff) != slot) throw std::invalid_argument("unit ID differs from slot");
    if (u.id != id) {
        // Changing the generation updates both local keys without relocating
        // the unit, its movement state or any borrowed experience references.
        auto record = owner.units.extract(u.id);
        auto moving = owner.movement.units.extract(record.key());
        record.key() = moving.key() = id;
        owner.units.insert(std::move(record));
        owner.movement.units.insert(std::move(moving));
        u.id = u.health.id = u.trade.key.id = u.archaeology.unit = id;
    }
    read_body(in, version, u, owner.movement.units.at(id));
}

// Continuation of both entry paths, after the version and full ID.
// Linux XP2 RVA 0x2c231f0
std::istream& UnitStream::read_body(std::istream& in, Id version, Unit& u, Moving& m) const {
    auto& player = grants.players.at(u.owner);
    auto& ops = u.operations;
    const auto hashes = unit_hashes(grants);
    u.type = city_operations::Types<ProductionKind::unit>{hashes}.Read(in);
    const auto* def = u.GetDefinition(grants);
    get(in, u.ai_type, u.controller, u.goal, ops.location, u.direction);
    if (take<Id>(in) != u.owner) throw std::invalid_argument("unit owner differs from roster");
    m.owner = u.owner;
    get(in, m.original_owner);
    versioned(in, version, 9, u.levied, u.owner != m.original_owner);
    const auto formation = take<Hash>(in);
    const auto* group = player.movement.formations.Find(formation);
    m.formation = group ? std::optional{group->GetID()} : std::nullopt;
    u.unresolved_formation = !group && formation != none ? std::optional{formation} : std::nullopt;
    get(in, u.military_formation, ops.automation, m.activity, u.health.damage, ops.fortify_turns,
        u.veteran.discount, m.remaining_q8);
    u.health.fortify_turns = ops.fortify_turns;
    versioned(in, version, 8, m.attacks_remaining, Id{1});
    get(in, ops.timer, u.build_charges);
    versioned(in, version, 16, u.park_charges);
    versioned(in, version, 25, u.action_charges);
    versioned(in, version, 2, u.air_slot_modifier);
    versioned(in, version, 6, u.dominant_on_conquer);
    get(in, u.barbarian_tribe);
    versioned(in, version, 12, u.barbarian_target, Id{-1});
    if (version >= 23) get(in, u.disaster_charges);
    versioned(in, version, 24, u.health.strength_per_era);
    get(in, m.embarked, ops.delayed_death, m.immobile, u.processed_turn,
        ops.needs_movement_completion, m.eligible_to_heal, u.hidden_before_forfeit);
    u.trade.delayed_death = u.health.delayed_death = ops.delayed_death;
    u.health.eligible_to_heal = m.eligible_to_heal;
    versioned(in, version, 15, u.hidden_visibility_forfeited);
    m.hidden_visibility = u.hidden_before_forfeit && !u.hidden_visibility_forfeited;
    get(in, m.ignore_terrain_cost, m.ignores_zoc);
    versioned(in, version, 2, u.zoc, def && def->zoc);
    get(in, u.vision.through_features);
    versioned(in, version, 18, u.vision.through_terrain);
    get(in, u.attack_after_moving);
    if (version >= 28) get(in, m.move_after_attacking);
    else if (version >= 3) m.move_after_attacking = take<bool>(in);
    versioned(in, version, 11, m.needs_attention);
    versioned(in, version, 22, u.ignore_resource_maintenance);
    if (auto* upkeep = maintenance ? maintenance(u) : nullptr) {
        upkeep->hidden_visibility = u.hidden_before_forfeit;
        upkeep->hidden_visibility_forfeited = u.hidden_visibility_forfeited;
        upkeep->ignore = u.ignore_resource_maintenance;
    }
    ReadHealth(in, u, m);
    if (version >= 14) ReadReligiousHealth(in, u);
    read_record(Record::combat, in, u, m);
    ReadMovement(in, m);
    ReadSight(in, u);
    ReadRange(in, u);
    if (version >= 10) {
        u.vision.plots.clear();
        for (auto count = take<Hash>(in); count; --count) ReadPlot(in, u.vision.plots.emplace_back(0, 0));
    }

    if (version >= 13) get_array(in, types.abilities, u.veteran.abilities);
    else {
        std::vector<bool> possessed;
        get_array(in, types.abilities, possessed);
        u.veteran.abilities.assign(possessed.begin(), possessed.end());
    }
    get_array(in, types.terrain, m.invalid_terrain);
    m.ignore_terrain.resize(types.terrain.size());
    m.ignore_feature.resize(types.features.size());
    u.points_per_kill.resize(types.person_classes.size());
    u.points_per_strength.resize(types.person_classes.size());
    if (version >= 2) {
        get_array(in, types.terrain, m.ignore_terrain);
        get_array(in, types.features, m.ignore_feature);
    }
    if (version >= 7) get_array(in, types.person_classes, u.points_per_kill);
    if (version >= 27) get_array(in, types.person_classes, u.points_per_strength);
    if (version >= 21) {
        get_classes(in, u.bypass_classes, u.bypass_order);
        get_classes(in, u.wall_attack_classes, u.wall_attack_order);
    } else if (version >= 19) {
        std::vector<Id> bypass, attack;
        get_array(in, types.promotion_classes, bypass);
        get_array(in, types.promotion_classes, attack);
        for (Hash i = 0; i < bypass.size(); ++i) {
            if (bypass[i] > 0) ++u.bypass_classes[types.promotion_classes[i]];
            if (attack[i] > 0) ++u.wall_attack_classes[types.promotion_classes[i]];
        }
    }

    ReadExperience(in, grants.GetExperience(u));
    ReadPerson(in, u);
    ReadReligion(in, u, m);
    if (version >= 17) read_record(Record::rock_band, in, u, m);
    ReadTrade(in, u.trade);
    if (version >= 4) ReadArchaeology(in, u);
    if (version >= 5) read_record(Record::espionage, in, u, m);
    read_record(Record::attributes, in, u, m);
    unit_operations::Codec{registry}.ReadQueue(in, ops.queue);
    if (version >= 20) read_disabled(in, u.disabled_operations);
    if (version >= 26) ReadHero(in, u);
    read_record(Record::properties, in, u, m);
    u.SetAiPlanner(nullptr);
    u.GetAutoArchive() = unit_lifetime::GetComponentID(u).GetBits();
    if (archive_changed) archive_changed(u);
    InitializePostLoad(u, m);
    refresh_views(grants, u, m);
    return in;
}

namespace {
constexpr Id units_version = 22;
using Entry = PlayerUnitProduction::Entry;

void put_entries(std::ostream& out, Rows rows, const std::vector<Entry>& entries, auto field) {
    if (rows.size() != entries.size()) throw std::invalid_argument("unit production size mismatch");
    put(out, Hash(rows.size()));
    for (Hash i = 0; i < rows.size(); ++i) put(out, rows[i], entries[i].*field);
}

template<class T>
void get_entries(std::istream& in, Rows rows, std::vector<Entry>& entries, T Entry::*field) {
    for (auto count = take<Hash>(in); count; --count) {
        const auto index = index_of(rows, take<Hash>(in));
        const auto value = take<T>(in);
        if (index >= 0) entries[index].*field = value;
    }
}

void get_list(std::istream& in, auto& values, auto read) {
    values.clear();
    for (auto count = take<Hash>(in); count; --count) read(values.emplace_back());
}

void check_training(const PlayerUnitStream& stream) {
    const auto& training = stream.manager.training;
    if (training.definitions.size() != stream.unit.grants.types.size())
        throw std::invalid_argument("unit training definitions differ from roster");
    if (const auto* live = training.creation; live &&
        (&live->grants != &stream.unit.grants || live->owner != stream.manager.owner.movement.formations.owner))
        throw std::invalid_argument("unit training bound to another player");
}
} // namespace

// Linux XP2 RVA 0x2ba18e0
void PlayerUnitStream::WriteSelection(std::ostream& out, const RandomPromotionSelection& row) const {
    put(out, units_version, hash_of(unit.types.promotions, row.promotion), row.count);
}

// Linux XP2 RVA 0x2ba1920
void PlayerUnitStream::ReadSelection(std::istream& in, RandomPromotionSelection& row) const {
    take<Id>(in);
    row.promotion = index_of(unit.types.promotions, take<Hash>(in));
    get(in, row.count);
}

// Linux XP2 RVA 0x2ba1960
void PlayerUnitStream::WriteProposed(std::ostream& out, const ProposedPromotion& row) const {
    put(out, units_version, hash_of(unit.types.promotions, row.promotion), row.unit);
}

// Linux XP2 RVA 0x2ba19a0
void PlayerUnitStream::ReadProposed(std::istream& in, ProposedPromotion& row) const {
    take<Id>(in);
    row.promotion = index_of(unit.types.promotions, take<Hash>(in));
    get(in, row.unit);
}

// Linux XP2 RVA 0x2ba19e0
void PlayerUnitStream::WriteBase(std::ostream& out, const BasePromotion& row) const {
    put(out, units_version, hash_of(unit_hashes(unit.grants), row.type),
        hash_of(unit.types.promotions, row.promotion), row.count);
}

// Linux XP2 RVA 0x2ba1a30
void PlayerUnitStream::ReadBase(std::istream& in, BasePromotion& row) const {
    take<Id>(in);
    row.type = index_of(unit_hashes(unit.grants), take<Hash>(in));
    row.promotion = index_of(unit.types.promotions, take<Hash>(in));
    get(in, row.count);
}

// Linux XP2 RVA 0x2ba1a80
std::ostream& PlayerUnitStream::Write(std::ostream& out) const {
    check_training(*this);
    const auto& owner = manager.owner;
    const auto& production = manager.training.player;
    const auto& entries = production.entries;
    const auto& promotions = manager.promotions;
    put(out, units_version);
    WriteContainer(out);
    const auto hashes = unit_hashes(unit.grants);
    put_entries(out, hashes, entries, &Entry::cost);
    put_entries(out, hashes, entries, &Entry::multiplier_q8);
    put_entries(out, hashes, entries, &Entry::extra_copies);
    put_array(out, unit.types.promotion_classes, manager.wall_attack_by_class);
    put_entries(out, hashes, entries, &Entry::build_disabled);
    put(out, manager.no_settling, manager.no_foreign_heal, manager.no_neutral_heal);
    put(out, Hash(owner.on_district.size()));
    for (const auto& [district, grants] : owner.on_district) {
        put(out, district, Hash(grants.size()));
        for (auto [type, count] : grants) put(out, type, count);
    }
    if (production.free_passes.size() > INT32_MAX) throw std::length_error("too many unit free passes");
    put(out, Id(production.free_passes.size()));
    for (Id type : production.free_passes) put(out, hash_of(hashes, type));
    put(out, Hash(manager.embark_passes.size()));
    for (Id type : manager.embark_passes) put(out, hash_of(hashes, type));
    put(out, manager.extra_build);
    put_array(out, hashes, manager.extra_build_by_type);
    put(out, manager.extra_spread, manager.embarked_modifier, manager.upgrade_on_conquest);
    put(out, Hash(promotions.selections.size()));
    for (const auto& row : promotions.selections) WriteSelection(out, row);
    put(out, Hash(promotions.proposed.size()));
    for (const auto& row : promotions.proposed) WriteProposed(out, row);
    put(out, Hash(owner.base_promotions.size()));
    for (const auto& row : owner.base_promotions) WriteBase(out, row);
    put(out, Hash(promotions.unlimited.size()));
    for (Id type : promotions.unlimited) put(out, hash_of(hashes, type));
    for (Id civic : production.unlock_civics) put(out, hash_of(civics, civic));
    for (Id tech : production.unlock_techs) put(out, hash_of(technologies, tech));
    put(out, owner.peak_units);
    for (bool land : {true, false}) for (bool corps : {true, false})
        put(out, owner.GetModifiedArmyCorpsStrength(land, corps));
    put(out, manager.wall_attack, owner.album_sales_modifier, production.banned, production.favored,
        production.favored_modifier_q8, manager.upgrade_cost_q8);
    put_entries(out, hashes, entries, &Entry::resource_cost);
    put_array(out, resources, manager.fuel_demands);
    return out;
}

// Linux XP2 RVA 0x2ba1e60
std::istream& PlayerUnitStream::Read(std::istream& in) const {
    check_training(*this);
    auto& owner = manager.owner;
    auto& production = manager.training.player;
    auto& entries = production.entries;
    auto& promotions = manager.promotions;
    const auto version = take<Id>(in);
    if (version < 1 || version > units_version) throw std::invalid_argument("unsupported player units version");
    ReadContainer(in);
    const auto hashes = unit_hashes(unit.grants);
    entries.resize(hashes.size());
    get_entries(in, hashes, entries, &Entry::cost);
    get_entries(in, hashes, entries, &Entry::multiplier_q8);
    get_entries(in, hashes, entries, &Entry::extra_copies);
    if (version >= 19) get_array(in, unit.types.promotion_classes, manager.wall_attack_by_class);
    else if (version >= 16) get_list(in, manager.wall_attack_by_class, [&](Id& value) { get(in, value); });
    if (version >= 10) get_entries(in, hashes, entries, &Entry::build_disabled);
    else for (auto& entry : entries) entry.build_disabled = false;
    versioned(in, version, 10, manager.no_settling);
    versioned(in, version, 11, manager.no_foreign_heal);
    versioned(in, version, 11, manager.no_neutral_heal);
    if (version >= 7) {
        owner.on_district.clear();
        for (auto n = take<Hash>(in); n; --n) {
            auto& district = owner.on_district[take<Hash>(in)];
            for (auto m = take<Hash>(in); m; --m) {
                const auto type = take<Hash>(in);
                district[type] = take<Hash>(in);
            }
        }
    } else if (version >= 5) {
        std::vector<Id> obsolete;
        get_array(in, hashes, obsolete);
    }
    auto read_type = [&](Id& type) { type = index_of(hashes, take<Hash>(in)); };
    if (version >= 3) {
        const auto size = take<Id>(in);
        if (size < 0) throw std::invalid_argument("negative unit free pass count");
        // Version 3 also carries ReadArray's element count.
        const auto count = version == 3 ? take<Hash>(in) : Hash(size);
        production.free_passes.clear();
        for (Hash i = 0; i < count; ++i) {
            Id type;
            read_type(type);
            if (i < Hash(size)) production.free_passes.push_back(type);
        }
        if (count < Hash(size)) throw std::invalid_argument("short legacy unit pass array");
    }
    if (version >= 22) get_list(in, manager.embark_passes, read_type);
    get(in, manager.extra_build);
    manager.extra_build_by_type.resize(hashes.size());
    if (version >= 21) get_array(in, hashes, manager.extra_build_by_type);
    else if (manager.extra_build > 0)
        owner.ChangeExtraBuildCharges(index_of(hashes, 0x11d57532), manager.extra_build);
    get(in, manager.extra_spread);
    versioned(in, version, 6, manager.embarked_modifier);
    versioned(in, version, 12, manager.upgrade_on_conquest);
    get_list(in, promotions.selections, [&](auto& row) { ReadSelection(in, row); });
    get_list(in, promotions.proposed, [&](auto& row) { ReadProposed(in, row); });
    if (version >= 20) get_list(in, owner.base_promotions, [&](auto& row) { ReadBase(in, row); });
    if (version >= 2) get_list(in, promotions.unlimited, read_type);
    // The two old v3 enum arrays are consumed before the v4 defaults overwrite them.
    if (version == 3) for (int i = 0; i < 8; ++i) take<Id>(in);
    for (auto& civic : production.unlock_civics) civic = version >= 4 ? index_of(civics, take<Hash>(in)) : -1;
    for (auto& tech : production.unlock_techs) tech = version >= 4 ? index_of(technologies, take<Hash>(in)) : -1;
    versioned(in, version, 9, owner.peak_units, owner.GetCount());
    if (version >= 8) {
        for (bool land : {true, false}) for (bool corps : {true, false})
            get(in, owner.formation_strength[land][corps]);
    }
    versioned(in, version, 13, manager.wall_attack);
    versioned(in, version, 18, owner.album_sales_modifier);
    versioned(in, version, 15, production.banned, PurchaseYield::none);
    versioned(in, version, 15, production.favored, PurchaseYield::none);
    versioned(in, version, 15, production.favored_modifier_q8);
    versioned(in, version, 17, manager.upgrade_cost_q8);
    if (version >= 14) get_entries(in, hashes, entries, &Entry::resource_cost);
    else {
        for (std::size_t i = 0; i < entries.size(); ++i) {
            const auto& def = manager.training.definitions[i];
            if (def.strategic_resource != -1 && def.resource_cost)
                entries[i].resource_cost = AdjustWholeForGameSpeed(manager.training.economic, *def.resource_cost);
        }
    }
    if (version >= 18) get_array(in, resources, manager.fuel_demands);
    else manager.fuel_demands.assign(resources.size(), 0);

    manager.training.SetCanEverTrain(traits);
    if (!manager.training.creation) owner.build_units = production.build_units;
    for (auto it = owner.Begin(); it != owner.End();) {
        auto& u = it->second;
        if (u.GetDefinition(unit.grants)) {
            owner.RefreshFormationStrength(u);
            ++it;
        } else {
            if (discard) discard(u);
            ReleaseUnit(u);
            it = owner.RemoveUnitSlot(it);
        }
    }
    return in;
}

} // namespace c6::initialization
