#include "GameCore/City/Instance.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/City/UnitTraining.hpp"
#include "Serialization/UnitStream.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameEffects/Validation.hpp"

#include "GameCore/Messages/CityOperation.hpp"
#include "GameCore/Unit/Espionage.hpp"
#include "Serialization/Hash.hpp"
#include "Serialization/MessageStream.hpp"
#include "GameCore/Unit/Promotions.hpp"
#include "Serialization/PropertyStream.hpp"
#include "Serialization/StringStream.hpp"
#include "GameCore/City/Training.hpp"
#include "GameCore/Unit/Activation.hpp"
#include "GameCore/Unit/Manager.hpp"

#include <algorithm>
#include <stdexcept>

namespace Simulation::Initialization {
namespace {
namespace wire = MessageStream;
using Unit = GameCore::Unit::Instance;
using Moving = Simulation::Movement::Unit;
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

void get_list(std::istream& in, auto& values, auto read) {
    values.clear();
    for (auto count = take<Hash>(in); count; --count) read(values.emplace_back());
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
    wire::WriteProperties(out, values, wire::PropertyKeys::empty_names);
}

void UnitStream::ReadScalarProperties(std::istream& in, Unit& u) {
    wire::ReadProperties(in, u.properties, {.register_key = [](const char*) {
        throw std::invalid_argument("named unit property");
    }});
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

// Linux XP2 RVA 0x2c24370
void UnitStream::WriteCombat(std::ostream& out, const Unit& u, const Moving& m) const {
    const auto& h = u.health;
    put(out, Id{28}, h.versus_barbarian, h.friendly_territory, h.bypass_walls, h.enable_wall_attack,
        h.cannot_attack, h.flanking_percent, h.support_percent, h.attack_per_luxury,
        h.advanced_pillaging, h.plunder_percent, m.bypass_combat, h.no_reduction_for_damage,
        h.raid.capture_combat);
    const auto hashes = unit_hashes(grants);
    Serialization::WriteIndexToHash(out, h.captured_combat_unit_type, CityOperations::ProductionHashes{hashes});
    put(out, h.bonus_attacks, h.raid.conduct, h.raid.bonus, h.reduction_percent, h.post_combat_heal,
        h.force_retreat, h.higher_visibility, h.each_visibility, h.per_adjacent_levy, h.per_ally,
        h.fuel_reduction, h.per_unused_move, h.raid.advanced, h.attack_district, h.ignore_district_penalty,
        h.blast_resistance, h.fallout_resistance, h.water_resistance, h.per_holy_city,
        h.per_military_policy, h.per_neighbor, m.fight_while_embarked, h.anti_air_modifier,
        h.combat_modifier, h.ranged_modifier, h.bombard_modifier, h.direct_loyalty_damage);
}

// Linux XP2 RVA 0x2c24590
void UnitStream::ReadCombat(std::istream& in, Unit& u, Moving& m) const {
    auto& h = u.health;
    const auto version = take<Id>(in);
    get(in, h.versus_barbarian, h.friendly_territory, h.bypass_walls, h.enable_wall_attack, h.cannot_attack);
    versioned(in, version, 2, h.flanking_percent);
    versioned(in, version, 2, h.support_percent);
    versioned(in, version, 6, h.attack_per_luxury);
    versioned(in, version, 2, h.advanced_pillaging);
    versioned(in, version, 3, h.plunder_percent);
    versioned(in, version, 4, m.bypass_combat);
    versioned(in, version, 7, h.no_reduction_for_damage);
    versioned(in, version, 5, h.raid.capture_combat);
    if (version >= 5) {
        const auto hashes = unit_hashes(grants);
        h.captured_combat_unit_type = Serialization::ReadHashToIndex(in, CityOperations::ProductionHashes{hashes});
    } else h.captured_combat_unit_type = -1;
    versioned(in, version, 8, h.bonus_attacks);
    versioned(in, version, 9, h.raid.conduct);
    versioned(in, version, 9, h.raid.bonus);
    versioned(in, version, 10, h.reduction_percent);
    versioned(in, version, 11, h.post_combat_heal);
    versioned(in, version, 12, h.force_retreat);
    versioned(in, version, 13, h.higher_visibility);
    versioned(in, version, 13, h.each_visibility);
    versioned(in, version, 14, h.per_adjacent_levy);
    versioned(in, version, 15, h.per_ally);
    versioned(in, version, 16, h.fuel_reduction);
    versioned(in, version, 16, h.per_unused_move);
    versioned(in, version, 17, h.raid.advanced);
    versioned(in, version, 18, h.attack_district);
    versioned(in, version, 19, h.ignore_district_penalty);
    versioned(in, version, 20, h.blast_resistance);
    versioned(in, version, 20, h.fallout_resistance);
    versioned(in, version, 23, h.water_resistance);
    versioned(in, version, 25, h.per_holy_city);
    versioned(in, version, 28, h.per_military_policy);
    versioned(in, version, 26, h.per_neighbor);
    versioned(in, version, 21, m.fight_while_embarked);
    h.can_fight_embarked = m.fight_while_embarked;
    versioned(in, version, 22, h.anti_air_modifier);
    versioned(in, version, 24, h.combat_modifier);
    versioned(in, version, 24, h.ranged_modifier);
    versioned(in, version, 24, h.bombard_modifier);
    versioned(in, version, 27, h.direct_loyalty_damage);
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
void UnitStream::WritePlot(std::ostream& out, const GameCore::Unit::Sight::PlotEntry& plot) {
    put(out, plot.distance, plot.plot);
}

// Linux XP2 RVA 0x2c45910
void UnitStream::ReadPlot(std::istream& in, GameCore::Unit::Sight::PlotEntry& plot) {
    get(in, plot.distance, plot.plot);
}

// Linux XP2 RVA 0x2c17db0
void UnitStream::WriteExperience(std::ostream& out, const GameCore::Unit::Experience& xp) const {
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
void UnitStream::ReadExperience(std::istream& in, GameCore::Unit::Experience& xp) const {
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
    const auto& person = u.GetGreatPerson();
    put(out, Id{1}, hash_of(types.individuals, int(person.m_eIndividual)),
        hash_of(types.person_classes, int(person.m_eClass)), person.m_iActionCharges);
}

// Linux XP2 RVA 0x2c19500
void UnitStream::ReadPerson(std::istream& in, Unit& u) const {
    (void)take<Id>(in);
    auto& person = u.EditGreatPerson();
    person.m_eIndividual = GameCore::GreatPersonIndividualTypes(index_of(types.individuals, take<Hash>(in)));
    person.m_eClass = GameCore::GreatPersonClassTypes(index_of(types.person_classes, take<Hash>(in)));
    get(in, person.m_iActionCharges);
}

// Linux XP2 RVA 0x2c43db0
void UnitStream::WritePopulation(std::ostream& out, const ReligiousUnits::InitiationYieldPopulation& entry) {
    put(out, Id{1}, entry.yield, entry.amount);
}

// Linux XP2 RVA 0x2c43df0
void UnitStream::ReadPopulation(std::istream& in, ReligiousUnits::InitiationYieldPopulation& entry) {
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
    r.parent = GameCore::Unit::Religion::Parent{u.owner, u.id};
}

// Linux XP2 RVA 0x2c44af0
void UnitStream::WriteRockBand(std::ostream& out, const GameCore::Unit::RockBand& band) const {
    // XP2 writes every definition in collection order, including unmodified venues.
    auto write = [&](Rows rows, const auto& modifiers) {
        std::vector<Id> values(rows.size());
        for (auto [index, amount] : modifiers) {
            if (!amount) continue;
            if (Hash(index) >= rows.size()) throw std::invalid_argument("missing Rock Band definition");
            values[index] = amount;
        }
        put_array(out, rows, values);
    };
    put(out, Id{10}, band.max_level, band.max_promotions, band.level, band.sales, band.loyalty,
        band.levels.national_park, band.tourism.national_park, band.levels.natural_wonder,
        band.tourism.natural_wonder, band.range, band.range_percent, band.convert, band.peace);
    write(types.yields, band.yields);
    put(out, Hash(band.concerts.size()));
    for (Id plot : band.concerts) put(out, plot);
    write(types.districts, band.levels.districts);
    write(types.improvements, band.levels.improvements);
    write(types.districts, band.tourism.districts);
    write(types.improvements, band.tourism.improvements);
}

// Linux XP2 RVA 0x2c44c50
void UnitStream::ReadRockBand(std::istream& in, GameCore::Unit::RockBand& band) const {
    if (take<Id>(in) != 10) throw std::invalid_argument("unsupported Rock Band record");
    auto read = [&](Rows rows, auto& modifiers) {
        std::vector<Id> values;
        get_array(in, rows, values);
        modifiers.clear();
        for (Hash i = 0; i < values.size(); ++i)
            if (values[i]) modifiers.emplace(Id(i), values[i]);
    };
    get(in, band.max_level, band.max_promotions, band.level, band.sales, band.loyalty,
        band.levels.national_park, band.tourism.national_park, band.levels.natural_wonder,
        band.tourism.natural_wonder, band.range, band.range_percent, band.convert, band.peace);
    read(types.yields, band.yields);
    band.concerts.clear();
    for (auto count = take<Hash>(in); count; --count) band.concerts.push_back(take<Id>(in));
    read(types.districts, band.levels.districts);
    read(types.improvements, band.levels.improvements);
    read(types.districts, band.tourism.districts);
    read(types.improvements, band.tourism.improvements);
}

// Linux XP2 RVA 0x2c48500
void UnitStream::WriteTrade(std::ostream& out, const GameCore::Unit::Trade& t) {
    put(out, Id{2});
    for (auto city : {t.origin, t.destination})
        put(out, GameCore::Player::ComponentID{GameCore::PlayerTypes(city.owner), city.id, GameCore::Player::ComponentID::CITY});
    for (auto amount : t.plunder_immunity) put(out, amount);
}

// Linux XP2 RVA 0x2c48550
void UnitStream::ReadTrade(std::istream& in, GameCore::Unit::Trade& t) {
    const auto version = take<Id>(in);
    for (auto* city : {&t.origin, &t.destination}) {
        const auto key = take<GameCore::Player::ComponentID>(in);
        if (key.GetType() != GameCore::Player::ComponentID::CITY) throw std::invalid_argument("expected a city component");
        *city = {int(key.GetOwner()), key.GetID()};
    }
    if (version >= 2) for (auto& amount : t.plunder_immunity) get(in, amount);
}

// Linux XP2 RVA 0x2c11e30
void UnitStream::WriteArchaeology(std::ostream& out, const Unit& u) const {
    const auto& a = u.archaeology;
    put(out, Id{4}, a.home_city);
    Serialization::WriteIndexToHash(out, a.home_building, CityOperations::ProductionHashes{types.buildings});
    put(out, a.artifact, a.work, a.can_extract_sea, a.choosing);
}

// Linux XP2 RVA 0x2c11ea0
void UnitStream::ReadArchaeology(std::istream& in, Unit& u) const {
    auto& a = u.archaeology;
    const auto version = take<Id>(in);
    get(in, a.home_city);
    a.home_building = Serialization::ReadHashToIndex(in, CityOperations::ProductionHashes{types.buildings});
    get(in, a.artifact);
    if (version == 3) (void)take<Id>(in);
    versioned(in, version, 2, a.work, Id{-1});
    get(in, a.can_extract_sea);
    versioned(in, version, 3, a.choosing);
    if (a.home_city == none) return;
    if (subscribe_home) return subscribe_home(u);
    auto* manager = grants.game.components ? GameCore::Unit::Manager::Edit(*grants.game.components) : nullptr;
    if (!manager || &manager->world.grants != &grants)
        throw std::invalid_argument("missing archaeology home city manager");
    a.SubscribeHome(*manager, u);
}

namespace {
constexpr Id espionage_version = 7;
using GameCore::UnitOperationTypes;
using GameCore::Unit::Espionage;
using GameCore::Unit::EspionageBonus;
using GameCore::Unit::EspionageTimeReduction;
}

// Linux XP2 RVA 0x2c15aa0
void UnitStream::WriteEspionageBonus(std::ostream& out, const UnitOperations::Definitions& definitions, const EspionageBonus& row) {
    put(out, espionage_version);
    Serialization::WriteIndexToHash(out, Hash(row.m_eOperationType), definitions);
    put(out, row.m_bOffensive, row.m_iAmount);
}

// Linux XP2 RVA 0x2c15af0
void UnitStream::ReadEspionageBonus(std::istream& in, const UnitOperations::Definitions& definitions, EspionageBonus& row) {
    (void)take<Id>(in);
    row.m_eOperationType = UnitOperationTypes(Serialization::ReadHashToIndex(in, definitions));
    get(in, row.m_bOffensive, row.m_iAmount);
}

// Linux XP2 RVA 0x2c15b40
void UnitStream::WriteTimeReduction(std::ostream& out, const UnitOperations::Definitions& definitions, const EspionageTimeReduction& row) {
    put(out, espionage_version);
    Serialization::WriteIndexToHash(out, Hash(row.m_eOperationType), definitions);
    put(out, row.m_iReductionPercent);
}

// Linux XP2 RVA 0x2c15b80
void UnitStream::ReadTimeReduction(std::istream& in, const UnitOperations::Definitions& definitions, EspionageTimeReduction& row) {
    (void)take<Id>(in);
    row.m_eOperationType = UnitOperationTypes(Serialization::ReadHashToIndex(in, definitions));
    get(in, row.m_iReductionPercent);
}

// Linux XP2 RVA 0x2c15bc0
void UnitStream::WriteEspionage(std::ostream& out, const Espionage& spy) const {
    const auto& definitions = spy.types->definitions;
    put(out, espionage_version, Hash(spy.bonuses.size()));
    for (const auto& row : spy.bonuses) WriteEspionageBonus(out, definitions, row);
    put(out, Hash(spy.reductions.size()));
    for (const auto& row : spy.reductions) WriteTimeReduction(out, definitions, row);
    Serialization::WriteIndexToHash(out, Hash(spy.m_eOperation), definitions);
    put(out, spy.end_turn, spy.destination, spy.establish_reduction, spy.escape_boost, spy.boost_all,
        spy.nerf_all_enemies, spy.visibility_reduction, spy.counterspy_entire_city, spy.adjacent_level_boost);
    Serialization::WriteIndexToHash(out, spy.escape_route, CityOperations::ProductionHashes{types.districts});
    put(out, spy.escaping, hash_of(types.technologies, spy.stolen_boost), spy.gold, spy.great_work);
}

// Linux XP2 RVA 0x2c15cc0
void UnitStream::ReadEspionage(std::istream& in, Espionage& spy) const {
    const auto& definitions = spy.types->definitions;
    const auto version = take<Id>(in);
    get_list(in, spy.bonuses, [&](auto& row) { ReadEspionageBonus(in, definitions, row); });
    if (version >= 2)
        get_list(in, spy.reductions, [&](auto& row) { ReadTimeReduction(in, definitions, row); });
    spy.SetOperation(Serialization::ReadHashToIndexVersioned(in, definitions, version, 6, -1));
    versioned(in, version, 2, spy.end_turn);
    versioned(in, version, 3, spy.destination, PlotCoord{-9999, -9999});
    versioned(in, version, 2, spy.establish_reduction);
    versioned(in, version, 2, spy.escape_boost);
    versioned(in, version, 2, spy.boost_all);
    versioned(in, version, 7, spy.nerf_all_enemies);
    versioned(in, version, 2, spy.visibility_reduction);
    versioned(in, version, 2, spy.counterspy_entire_city);
    versioned(in, version, 7, spy.adjacent_level_boost);
    spy.escape_route = version >= 4 ? Serialization::ReadHashToIndex(in, CityOperations::ProductionHashes{types.districts}) : -1;
    versioned(in, version, 5, spy.escaping);
    spy.stolen_boost = version >= 2 ? index_of(types.technologies, take<Hash>(in)) : -1;
    versioned(in, version, 2, spy.gold);
    versioned(in, version, 2, spy.great_work, Id{-1});
}

// Linux XP2 RVA 0x2c20e30
void UnitStream::WriteAttributes(std::ostream& out, const Unit& u) {
    wire::WriteAttributes(out, u.attributes, u.attribute_arrays);
}

// Linux XP2 RVA 0x2c20dc0
void UnitStream::ReadAttributes(std::istream& in, Unit& u) {
    wire::ReadAttributes(in, u.attributes, u.attribute_arrays);
}

Espionage& UnitStream::spy_for(const Unit& u) const {
    if (!espionage) throw std::invalid_argument("missing unit espionage binding");
    auto& spy = espionage(u);
    if (spy.m_pUnit.get() != &u || &spy.types->definitions != grants.operation_definitions)
        throw std::invalid_argument("unit espionage binding mismatch");
    return spy;
}

// Linux XP2 RVA 0x2c1bb20
void UnitStream::WriteHero(std::ostream& out, const Unit& u) const {
    auto origin = u.hero_origin;
    if (origin == GameCore::Player::ComponentID{}) origin.SetType(GameCore::Player::ComponentID::CITY);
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

void write_disabled(std::ostream& out, const std::optional<UnitOperations::Disabled>& blocked) {
    if (!blocked) {
        put(out, Hash{0});
        return;
    }
    const auto& definitions = blocked->definitions.get();
    put(out, definitions.size());
    for (Hash i = 0; i < definitions.size(); ++i)
        put(out, definitions.At(i)->GetTypeHash(), blocked->values.at(i));
}

void read_disabled(std::istream& in, std::optional<UnitOperations::Disabled>& blocked) {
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
    u.health.owner_healing = &player.healing;
    m.combat_unit_id = u.id;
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
    u.health.formation = u.military_formation == 1 ? Combat::MilitaryFormation::corps
        : u.military_formation == 2 ? Combat::MilitaryFormation::army : Combat::MilitaryFormation::standard;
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
    Serialization::WriteIndexToHash(out, u.type, CityOperations::ProductionHashes{hashes});
    put(out, u.ai_type, u.controller, u.goal, ops.location, u.direction, u.owner, m.original_owner,
        u.levied, u.unresolved_formation.value_or(m.formation.value_or(none)), u.military_formation,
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
    WriteCombat(out, u, m);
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
    WriteRockBand(out, u.GetRockBand());
    WriteTrade(out, u.trade);
    WriteArchaeology(out, u);
    WriteEspionage(out, spy_for(u));
    WriteAttributes(out, u);
    UnitOperations::Codec{registry}.WriteQueue(out, ops.queue);
    write_disabled(out, u.disabled_operations);
    WriteHero(out, u);
    write_properties(out, u, m);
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

void UnitStream::ReadSlot(std::istream& in, GrantPlayer& owner, Hash slot,
                          const std::function<void(GameCore::Unit::Instance&, Hash)>& rekey) const {
    auto& u = *owner.AddUnitSlotAt(slot);
    const auto version = take<Id>(in);
    grants.ResetUnit(u);
    const auto id = take<Hash>(in);
    if ((id & 0xffff) != slot) throw std::invalid_argument("unit ID differs from slot");
    if (u.id != id) {
        // Changing the generation updates both local keys without relocating
        // the unit, its movement state or any borrowed experience references.
        const Hash previous = u.id;
        auto moving = owner.movement.units.extract(previous);
        moving.key() = id;
        owner.movement.units.insert(std::move(moving));
        u.id = u.health.id = u.trade.key.id = u.archaeology.unit = id;
        u.EditRockBand().parent = UnitLifetime::GetComponentID(u);
        if (rekey) rekey(u, previous);
    }
    read_body(in, version, u, owner.movement.units.at(id));
}

// Continuation of both entry paths, after the version and full ID.
// Linux XP2 RVA 0x2c231f0
std::istream& UnitStream::read_body(std::istream& in, Id version, Unit& u, Moving& m) const {
    auto& ops = u.operations;
    const auto hashes = unit_hashes(grants);
    u.type = Serialization::ReadHashToIndex(in, CityOperations::ProductionHashes{hashes});
    const auto* def = u.GetDefinition(grants);
    get(in, u.ai_type, u.controller, u.goal, ops.location, u.direction);
    if (take<Id>(in) != u.owner) throw std::invalid_argument("unit owner differs from roster");
    m.owner = u.owner;
    get(in, m.original_owner);
    versioned(in, version, 9, u.levied, u.owner != m.original_owner);
    RestoreFormationLink(u, grants, take<Hash>(in));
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
    ReadCombat(in, u, m);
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
    if (version >= 17) ReadRockBand(in, u.EditRockBand());
    ReadTrade(in, u.trade);
    if (version >= 4) ReadArchaeology(in, u);
    if (version >= 5) ReadEspionage(in, spy_for(u));
    ReadAttributes(in, u);
    UnitOperations::Codec{registry}.ReadQueue(in, ops.queue);
    if (version >= 20) read_disabled(in, u.disabled_operations);
    if (version >= 26) ReadHero(in, u);
    read_properties(in, u);
    u.SetAiPlanner(nullptr);
    u.GetAutoArchive() = UnitLifetime::GetComponentID(u).GetBits();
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
    put_array(out, hashes, production.build_disabled);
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
    if (take<Id>(in) != units_version) throw std::invalid_argument("unsupported player units version");
    ReadContainer(in);
    const auto hashes = unit_hashes(unit.grants);
    entries.resize(hashes.size());
    get_entries(in, hashes, entries, &Entry::cost);
    get_entries(in, hashes, entries, &Entry::multiplier_q8);
    get_entries(in, hashes, entries, &Entry::extra_copies);
    get_array(in, unit.types.promotion_classes, manager.wall_attack_by_class);
    get_array(in, hashes, production.build_disabled);
    get(in, manager.no_settling, manager.no_foreign_heal, manager.no_neutral_heal);
    owner.on_district.clear();
    for (auto n = take<Hash>(in); n; --n) {
        auto& district = owner.on_district[take<Hash>(in)];
        for (auto m = take<Hash>(in); m; --m) {
            const auto type = take<Hash>(in);
            district[type] = take<Hash>(in);
        }
    }
    auto read_type = [&](Id& type) { type = index_of(hashes, take<Hash>(in)); };
    const auto size = take<Id>(in);
    if (size < 0) throw std::invalid_argument("negative unit free pass count");
    production.free_passes.clear();
    for (Id i = 0; i < size; ++i) production.free_passes.push_back(index_of(hashes, take<Hash>(in)));
    get_list(in, manager.embark_passes, read_type);
    get(in, manager.extra_build);
    get_array(in, hashes, manager.extra_build_by_type);
    get(in, manager.extra_spread, manager.embarked_modifier, manager.upgrade_on_conquest);
    get_list(in, promotions.selections, [&](auto& row) { ReadSelection(in, row); });
    get_list(in, promotions.proposed, [&](auto& row) { ReadProposed(in, row); });
    get_list(in, owner.base_promotions, [&](auto& row) { ReadBase(in, row); });
    get_list(in, promotions.unlimited, read_type);
    for (auto& civic : production.unlock_civics) civic = index_of(civics, take<Hash>(in));
    for (auto& tech : production.unlock_techs) tech = index_of(technologies, take<Hash>(in));
    get(in, owner.peak_units);
    for (bool land : {true, false}) for (bool corps : {true, false})
        get(in, owner.formation_strength[land][corps]);
    get(in, manager.wall_attack, owner.album_sales_modifier, production.banned, production.favored,
        production.favored_modifier_q8, manager.upgrade_cost_q8);
    get_entries(in, hashes, entries, &Entry::resource_cost);
    get_array(in, resources, manager.fuel_demands);

    manager.training.SetCanEverTrain(traits);
    if (!manager.training.creation) owner.build_units = production.build_units;
    for (auto it = owner.Begin(); it != owner.End();) {
        auto& u = it->second;
        if (u.GetDefinition(unit.grants)) {
            owner.RefreshFormationStrength(u);
            ++it;
        } else {
            if (discard) discard(u);
            it = owner.RemoveUnitSlot(it);
        }
    }
    return in;
}

} // namespace Simulation::Initialization
