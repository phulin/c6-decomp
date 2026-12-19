#include "GameCore/City/Districts/Production.hpp"
#include "Serialization/Hash.hpp"
#include "GameCore/City/Founding.hpp"
#include "FAutoVariable.hpp"
#include "Serialization/CityStream.hpp"
#include "Serialization/ArrayStream.hpp"
#include "Serialization/StringStream.hpp"
#include "RecycledIDContainer.hpp"

#include <algorithm>
#include <stdexcept>

namespace Simulation {
namespace {
using Id = std::int32_t;
using Hash = std::uint32_t;
using Hashes = CityStream::Hashes;
using Record = GameCore::City::Instance;
using In = std::istream;
using Out = std::ostream;
constexpr Id city_version = 51;

template<class... Fields>
Out& put(Out& out, const Fields&... fields) {
    (MessageStream::Write(out, fields), ...);
    return out;
}

template<class... Fields>
In& get(In& in, Fields&... fields) {
    (MessageStream::Read(in, fields), ...);
    return in;
}

template<class T = Id>
T take(In& in) {
    T value;
    get(in, value);
    return value;
}

struct Version {
    In& in;
    Id number;
    explicit Version(In& in) : in(in), number(take(in)) {}

    template<class T>
    void since(Id first, T& field, T otherwise = {}) const {
        field = number >= first ? take<T>(in) : otherwise;
    }
};

Id lookup(Hashes rows, Hash key) {
    if (key < rows.size()) return Id(key);
    const auto it = std::ranges::find(rows, key);
    return it == rows.end() ? -1 : Id(it - rows.begin());
}

Hash hash(Hashes rows, Id index) {
    const auto i = lookup(rows, Hash(index));
    return i < 0 ? UINT32_MAX : rows[i];
}

Id index(In& in, Hashes rows) { return lookup(rows, take<Hash>(in)); }

template<class Rows, class Field = std::identity>
void write_array(Out& out, Hashes keys, const Rows& rows, Field field = {}) {
    if (keys.size() != rows.size()) throw std::invalid_argument("city catalog size mismatch");
    put(out, Hash(keys.size()));
    for (std::size_t i = 0; i < keys.size(); ++i) put(out, keys[i], std::invoke(field, rows[i]));
}

template<class Rows, class Field = std::identity>
void read_array(In& in, Hashes keys, Rows& rows, Field field = {}) {
    using Value = std::remove_cvref_t<std::invoke_result_t<Field, typename Rows::value_type&>>;
    rows.resize(keys.size());
    for (auto n = take<Hash>(in); n; --n) {
        const auto i = index(in, keys);
        const auto value = take<Value>(in);
        if (i >= 0) std::invoke(field, rows[i]) = value;
    }
}

template<class Rows, class Write>
void write_list(Out& out, const Rows& rows, Write write) {
    put(out, Hash(rows.size()));
    for (const auto& row : rows) write(row);
}

template<class Rows, class Read>
void read_list(In& in, Rows& rows, Read read) {
    auto n = take<Hash>(in);
    rows.clear();
    for (; n; --n) rows.push_back(read());
}

void write_rows(Out& out, const CityStream& codec, const auto& rows) {
    write_list(out, rows, [&](const auto& row) { codec.Write(out, row); });
}

template<class Rows, class... Args>
void read_rows(In& in, const CityStream& codec, Rows& rows, Args... args) {
    read_list(in, rows, [&] {
        typename Rows::value_type row{args...};
        codec.Read(in, row);
        return row;
    });
}

GameCore::Player::ComponentID component(WorkerCityID key) { return {GameCore::PlayerTypes(key.owner), key.id, GameCore::Player::ComponentID::CITY}; }

WorkerCityID city_key(In& in) {
    const auto id = take<GameCore::Player::ComponentID>(in);
    return {int(id.GetOwner()), id.GetID()};
}

} // namespace

// The city and economy specializations use the same counted byte format.
// Linux XP2 RVA 0x1ff5430
Out& CityStream::Write(Out& out, const std::string& text) const {
    return MessageStream::WriteString(out, text);
}

// Linux XP2 RVA 0x1ff4d20
In& CityStream::Read(In& in, std::string& text) const {
    return MessageStream::ReadString(in, text);
}

// Linux XP2 RVA 0x2890910
Out& CityStream::Write(Out& out, const GameCore::City::DynamicAdjacencyBonus& row) const {
    put(out, city_version);
    Serialization::WriteIndexToHash(out, int(row.m_eDistrict), production.districts);
    put(out, hash(production.features, int(row.m_eFeatureType)), hash(terrains, int(row.m_eTerrainType)),
        hash(improvements, int(row.m_eImprovementType)), row.m_bRiver, row.m_bAdjacentDistrict, row.m_iAppeal,
        hash(yields, int(row.m_eYield)), row.m_iTilesRequired, row.m_iAmount);
    return Write(out, std::string(row.m_szDescription.c_str(), row.m_szDescription.GetLength()));
}

// Linux XP2 RVA 0x28909f0
In& CityStream::Read(In& in, GameCore::City::DynamicAdjacencyBonus& row) const {
    Version v(in);
    row.m_eDistrict = GameCore::DistrictTypes(Serialization::ReadHashToIndex(in, production.districts));
    row.m_eFeatureType = GameCore::FeatureTypes(index(in, production.features));
    row.m_eTerrainType = GameCore::TerrainTypes(index(in, terrains));
    row.m_eImprovementType = GameCore::ImprovementTypes(v.number >= 51 ? index(in, improvements) : -1);
    v.since(27, row.m_bRiver);
    get(in, row.m_bAdjacentDistrict);
    v.since(15, row.m_iAppeal, -1);
    row.m_eYield = GameCore::YieldTypes(v.number >= 15 ? index(in, yields) : take(in));
    v.since(22, row.m_iTilesRequired, 1);
    get(in, row.m_iAmount);
    std::string description;
    Read(in, description);
    if (!description.empty()) row.m_szDescription.Assign(description.data(), description.size());
    return in;
}

// Linux XP2 RVA 0x2890bf0
Out& CityStream::Write(Out& out, const GameCore::City::YieldPerTerrainType& row) const {
    return put(out, city_version, hash(terrains, int(row.m_eTerrainType)), hash(yields, int(row.m_eYieldType)),
        row.m_xAmount.GetRaw());
}

// Linux XP2 RVA 0x2890c50
In& CityStream::Read(In& in, GameCore::City::YieldPerTerrainType& row) const {
    Version v(in);
    row.m_eTerrainType = GameCore::TerrainTypes(v.number >= 50 ? index(in, terrains) : -1);
    row.m_eYieldType = GameCore::YieldTypes(v.number >= 50 ? index(in, yields) : -1);
    row.m_xAmount.SetRaw(v.number >= 50 ? take(in) : 0);
    return in;
}

// Linux XP2 RVA 0x2890d00
Out& CityStream::Write(Out& out, const HappinessYield& row) const {
    return put(out, row.happiness, hash(person_classes, row.person_class), row.yield, row.percent, row.points);
}

// Linux XP2 RVA 0x2890d60
In& CityStream::Read(In& in, HappinessYield& row) const {
    row.happiness = Happiness(index(in, happiness));
    row.person_class = index(in, person_classes);
    return get(in, row.yield, row.percent, row.points);
}

// Linux XP2 RVA 0x2890db0
Out& CityStream::Write(Out& out, const PlotYield::TerrainModifier& row) const {
    return put(out, hash(terrains, row.terrain), hash(improvements, row.improvement),
               row.change.yield, row.change.amount);
}

// Linux XP2 RVA 0x2890e00
In& CityStream::Read(In& in, PlotYield::TerrainModifier& row) const {
    row.terrain = index(in, terrains);
    row.improvement = index(in, improvements);
    return get(in, row.change.yield, row.change.amount);
}

// Linux XP2 RVA 0x2890e50
Out& CityStream::Write(Out& out, const PlotYield::CityState::ValidTerrain& row) const {
    return put(out, hash(terrains, row.terrain), hash(improvements, row.improvement));
}

// Linux XP2 RVA 0x2890e80
In& CityStream::Read(In& in, PlotYield::CityState::ValidTerrain& row) const {
    row.terrain = index(in, terrains);
    row.improvement = index(in, improvements);
    return in;
}

// Linux XP2 RVA 0x2890eb0
Out& CityStream::Write(Out& out, const PlotYield::TerrainClassModifier& row) const {
    return put(out, hash(improvements, row.improvement), row.change.yield, row.change.amount);
}

// Linux XP2 RVA 0x2890ef0
In& CityStream::Read(In& in, PlotYield::TerrainClassModifier& row) const {
    row.improvement = index(in, improvements);
    return get(in, row.change.yield, row.change.amount);
}

// Linux XP2 RVA 0x2884a40
Out& CityStream::Write(Out& out, const FoundCity::CityDistricts& districts) const {
    put(out, 4);
    write_list(out, districts.ids, [&](Hash id) { put(out, id); });
    return put(out, districts.production ? districts.production->extra_districts : 0);
}

// Linux XP2 RVA 0x2884a90
In& CityStream::Read(In& in, FoundCity::CityDistricts& districts) const {
    districts.InitializeLists();
    Version v(in);
    read_list(in, districts.ids, [&] { return take<Hash>(in); });
    Id extra;
    v.since(2, extra);
    if (districts.production) districts.production->extra_districts = extra;
    else if (extra) throw std::invalid_argument("extra districts require a district manager");
    if (v.number == 3) {
        std::vector<bool> pillaged(production.districts.rows.size());
        for (auto n = take<Hash>(in); n; --n) {
            const auto type = Serialization::ReadHashToIndex(in, production.districts);
            auto flag = take<bool>(in);
            if (type >= 0) pillaged[type] = flag;
        }
        if (!districts.world || !districts.parent) throw std::invalid_argument("legacy district roster required");
        for (auto id : districts.ids)
            if (auto* district = districts.EditDistrictByID(id))
                district->SetPillaged(pillaged.at(district->state.type));
    }
    return in;
}

// Linux XP2 RVA 0x286e7b0
Out& CityStream::Write(Out& out, const GameCore::City::Citizens& c) const {
    put(out, 2);
    std::vector<Id> counts(c.plots.size());
    for (auto field : {&PlotWorkers::ordinary, &PlotWorkers::forced}) {
        std::ranges::transform(c.plots, counts.begin(), field);
        MessageStream::WriteArray(out, counts);
    }
    write_array(out, yields, c.focus, &WorkerYield::favored);
    write_array(out, yields, c.focus, &WorkerYield::disfavored);
    return put(out, c.unassigned, c.assigned, c.pending_post_load);
}

// Linux XP2 RVA 0x286e890
In& CityStream::Read(In& in, GameCore::City::Citizens& c) const {
    Version v(in);
    if (c.plots.empty()) c.plots.resize(FoundCity::CityHexspace::GetNumPlots());
    std::vector<Id> counts(c.plots.size());
    for (auto field : {&PlotWorkers::ordinary, &PlotWorkers::forced}) {
        const auto count = MessageStream::ReadArray(in, counts);
        for (std::size_t i = 0; i < std::min<std::size_t>(count, counts.size()); ++i)
            c.plots[i].*field = counts[i];
    }
    read_array(in, yields, c.focus, &WorkerYield::favored);
    read_array(in, yields, c.focus, &WorkerYield::disfavored);
    for (std::size_t i = 0; i < c.focus.size(); ++i) c.focus[i].index = Id(i);
    get(in, c.unassigned, c.assigned);
    v.since(2, c.pending_post_load, true);
    return in;
}

// Linux XP2 RVA 0x28b0ce0
void CityStream::LoadCitizens(In& in, GameCore::City::Citizens& citizens) const {
    Read(in, citizens);
}

// Linux XP2 RVA 0x289a380
In& CityStream::ReadCitizens(In& in, Record& city) const {
    LoadCitizens(in, city.citizens);
    return in;
}

// Linux XP2 RVA 0x28b0d00
void CityStream::DiscardCitizensDelta(In& in) const {
    FAutoVariable<GameCore::City::Citizens>::DummyLoadDelta([&](auto& temporary) {
        temporary.Construct(yields.size());
        Read(in, temporary);
    });
}

// Linux XP2 RVA 0x287f7d0
Out& CityStream::Write(Out& out, const Tourism::Modifier& row) const {
    return put(out, 17, hash(improvements, row.improvement), row.object, row.wonder, row.religious,
               row.percent, row.source);
}

// Linux XP2 RVA 0x287f840
In& CityStream::Read(In& in, Tourism::Modifier& row) const {
    Version v(in);
    row.improvement = index(in, improvements);
    get(in, row.object, row.wonder);
    v.since(11, row.religious);
    get(in, row.percent);
    v.since(12, row.source);
    return in;
}

// Linux XP2 RVA 0x287f8f0
Out& CityStream::Write(Out& out, const GameCore::City::Culture::GreatWorkYield& row) const {
    return put(out, 17, row.object, row.yield, row.change, row.percent);
}

// Linux XP2 RVA 0x287f950
In& CityStream::Read(In& in, GameCore::City::Culture::GreatWorkYield& row) const {
    Version v(in);
    get(in, row.object);
    v.since(8, row.yield, lookup(yields, 0x24f057ec)); // YIELD_FOOD
    v.since(7, row.change);
    return get(in, row.percent);
}

// Linux XP2 RVA 0x287f9e0
Out& CityStream::WriteCulture(Out& out, const State& state) const {
    const auto& c = state.record.turn.culture;
    put(out, 17, c.stored_q8, c.plots_acquired, c.expansion_modifier, hash(eras, c.min_era), c.enhanced_percent,
        c.improvement_percent, c.park_percent, c.green_percent);
    write_rows(out, *this, c.tourism_modifiers);
    write_rows(out, *this, c.great_work_yields);
    return put(out, c.expended_person_tiles, c.plots_from_culture, c.next_plot,
               c.per_feature, c.citizens_per_work, c.no_expansion);
}

// Linux XP2 RVA 0x287fad0
In& CityStream::ReadCulture(In& in, State& state) const {
    Version v(in);
    auto& c = state.record.turn.culture;
    get(in, c.stored_q8, c.plots_acquired, c.expansion_modifier);
    if (v.number == 2) { take(in); take<bool>(in); }
    c.min_era = v.number >= 2 ? index(in, eras) : -1;
    v.since(2, c.enhanced_percent);
    v.since(15, c.improvement_percent);
    v.since(15, c.park_percent);
    v.since(17, c.green_percent);
    if (v.number >= 3) read_rows(in, *this, c.tourism_modifiers);
    if (v.number >= 5) read_rows(in, *this, c.great_work_yields);
    v.since(6, c.expended_person_tiles);
    v.since(9, c.plots_from_culture);
    v.since(10, c.next_plot, -1);
    v.since(13, c.per_feature);
    v.since(14, c.citizens_per_work);
    v.since(16, c.no_expansion);
    return in;
}

// Linux XP2 RVA 0x2887340
Out& CityStream::Write(Out& out, const GameCore::City::Gold& g) const {
    put(out, 11, g.plot_cost_modifier);
    write_array(out, production.units.rows, g.unit_discount);
    write_array(out, production.buildings.rows, g.building_discount);
    write_array(out, production.districts.rows, g.district_discount);
    write_array(out, terrains, g.terrain_modifiers);
    put(out, g.siphoned_gold);
    write_array(out, production.buildings.rows, g.building_faith);
    write_array(out, production.units.rows, g.unit_faith);
    return put(out, g.purchase_districts, g.gold_per_citizen);
}

// Linux XP2 RVA 0x2887460
In& CityStream::Read(In& in, GameCore::City::Gold& g) const {
    Version v(in);
    get(in, g.plot_cost_modifier);
    if (v.number < 6) {
        if (v.number >= 3) read_list(in, g.unit_discount, [&] { return take(in); });
        if (v.number >= 5) read_list(in, g.building_discount, [&] { return take(in); });
    }
    const auto load = [&](Id first, Hashes types, std::vector<Id>& rows) {
        if (v.number >= first) read_array(in, types, rows);
        else rows.assign(types.size(), 0);
    };
    load(6, production.units.rows, g.unit_discount);
    load(6, production.buildings.rows, g.building_discount);
    load(9, production.districts.rows, g.district_discount);
    load(10, terrains, g.terrain_modifiers);
    v.since(2, g.siphoned_gold);
    if (v.number < 11) {
        // The old boolean lists are read into temporaries and discarded.
        if (v.number >= 4) for (int list = 0; list < 2; ++list) {
            for (auto n = take<Hash>(in); n; --n) {
                if (v.number >= 6) take<Hash>(in);
                take<bool>(in);
            }
        }
    } else {
        load(11, production.buildings.rows, g.building_faith);
        load(11, production.units.rows, g.unit_faith);
    }
    v.since(7, g.purchase_districts);
    v.since(8, g.gold_per_citizen);
    return in;
}

// Linux XP2 RVA 0x2889970
Out& CityStream::WriteGrowth(Out& out, const State& state) const {
    const auto& record = state.record;
    const auto& g = record.city.growth;
    const auto& h = record.growth.housing;
    const auto& a = record.growth.amenities;
    put(out, 23, g.food_q8, g.other_growth_q8, h.water_adjustment, h.building_adjustment,
        h.improvement_adjustment, h.district_adjustment, h.civics, a.entertainment_adjustment, a.civics,
        g.extra_appeal, g.universal_fresh_water, h.great_people, h.starting_era, h.great_works,
        a.great_people, a.religion, a.national_parks, a.starting_era, a.improvements,
        g.last_starving, g.last_food_focus, g.last_housing, g.last_low_amenities, a.city_states,
        a.governors, a.districts, a.natural_wonders, a.traits, h.no_fresh_water_housing,
        a.add_per_adjacent_luxury, a.per_qualifying_religion, a.minimum_followers);
    write_list(out, g.feature_appeal, [&](const GameCore::City::Growth::FeatureAppeal& row) {
        if (Hash(row.feature) >= production.features.size()) throw std::invalid_argument("city appeal feature");
        put(out, production.features[row.feature], row.amount);
    });
    return out;
}

// Linux XP2 RVA 0x2889bf0
In& CityStream::ReadGrowth(In& in, State& state) const {
    auto& record = state.record;
    auto& g = record.city.growth;
    auto& h = record.growth.housing;
    auto& a = record.growth.amenities;
    Version v(in);
    get(in, g.food_q8, g.other_growth_q8, h.water_adjustment, h.building_adjustment,
        h.improvement_adjustment, h.district_adjustment);
    v.since(2, h.civics);
    v.since(8, a.entertainment_adjustment);
    v.since(2, a.civics);
    v.since(3, g.extra_appeal);
    v.since(4, g.universal_fresh_water);
    v.since(5, h.great_people);
    v.since(12, h.starting_era);
    v.since(23, h.great_works);
    v.since(5, a.great_people);
    v.since(6, a.religion);
    v.since(10, a.national_parks);
    v.since(12, a.starting_era);
    v.since(15, a.improvements);
    if (v.number >= 9 && v.number <= 16) { take(in); take(in); }
    v.since(11, g.last_starving, INT32_MIN);
    v.since(13, g.last_food_focus, INT32_MIN);
    v.since(11, g.last_housing, INT32_MIN);
    v.since(11, g.last_low_amenities, INT32_MIN);
    v.since(14, a.city_states);
    v.since(16, a.governors);
    v.since(18, a.districts);
    v.since(19, a.natural_wonders);
    v.since(20, a.traits);
    v.since(22, h.no_fresh_water_housing);
    v.since(22, a.add_per_adjacent_luxury);
    v.since(21, a.per_qualifying_religion);
    v.since(21, a.minimum_followers);
    if (v.number >= 7) read_list(in, g.feature_appeal, [&] {
        return GameCore::City::Growth::FeatureAppeal{index(in, production.features), take(in)};
    });
    return in;
}

// Linux XP2 RVA 0x28c2810
Out& CityStream::Write(Out& out, const GameCore::City::ReligionInCity& row) const {
    return put(out, 5, hash(religions, static_cast<int>(row.m_eReligion)), row.m_iFollowers, row.m_xPressure.raw, row.m_bInitiationBonusPaid);
}

// Linux XP2 RVA 0x28c2870
In& CityStream::Read(In& in, GameCore::City::ReligionInCity& row) const {
    Version v(in);
    row.m_eReligion = GameCore::ReligionTypes(index(in, religions));
    get(in, row.m_iFollowers, row.m_xPressure.raw);
    v.since(4, row.m_bInitiationBonusPaid);
    return in;
}

// Linux XP2 RVA 0x28c28e0
Out& CityStream::Write(Out& out, const GameCore::City::Religion& r) const {
    put(out, 5, hash(religions, r.majority));
    write_rows(out, *this, r.entries);
    return put(out, hash(religions, r.next), r.turns, r.pressure_modifier, r.religious_combat_bonus,
               r.extra_religious_heal, r.ignore_pressure, r.ignore_combat, r.extra_promotions,
               hash(religions, r.previous_majority));
}

// Linux XP2 RVA 0x28c29b0
In& CityStream::Read(In& in, GameCore::City::Religion& r) const {
    Version v(in);
    r.majority = index(in, religions);
    r.entries.clear();
    const auto count = take<Hash>(in);
    r.entries.reserve(count);
    for (Hash i = 0; i < count; ++i) {
        r.entries.push_back();
        Read(in, r.entries.back());
    }
    r.next = v.number >= 2 ? index(in, religions) : -1;
    v.since(2, r.turns);
    v.since(3, r.pressure_modifier);
    v.since(3, r.religious_combat_bonus);
    v.since(3, r.extra_religious_heal);
    v.since(3, r.ignore_pressure);
    v.since(3, r.ignore_combat);
    v.since(3, r.extra_promotions);
    r.previous_majority = v.number >= 5 ? index(in, religions) : -1;
    return in;
}

// Linux XP2 RVA 0x28c6190
Out& CityStream::WriteResources(Out& out, const Record& record) const {
    const auto& r = record.resources;
    put(out, 10, r.GetCity().GetComponentID(), r.harvest_bonus);
    write_array(out, yields, r.by_count.values);
    write_array(out, yields, r.by_type.values);
    put(out, r.extra, r.diversity_bonus, record.growth.amenities.extra_per_local_luxury);
    write_array(out, terrains, r.terrain_modifiers);
    write_array(out, resources, r.specific_modifiers);
    return out;
}

// Linux XP2 RVA 0x28c6270
In& CityStream::ReadResources(In& in, Record& record) const {
    Version v(in);
    const auto key = take<GameCore::Player::ComponentID>(in);
    // A newly loaded city may still be staged outside the player roster.
    Record* parent = nullptr;
    if (key.IsValid()) {
        if (int(key.GetOwner()) == record.key.owner && (key.GetID() & 0xffff) == (record.key.id & 0xffff)) {
            parent = &record;
        } else if (auto* world = record.districts.world) {
            const auto owner = world->players.find(int(key.GetOwner()));
            if (owner != world->players.end())
                parent = owner->second.cities.Slots().Find(key.GetID());
        }
    }
    auto& r = record.resources;
    const auto plots = r.area ? r.area->plots : std::span<const GameCore::Map::Plot::CityAttributes>{};
    const auto rules = r.area ? r.area->improvements : std::span<const ImprovementHousingRule>{};
    r.Initialize(record, plots);
    // The payload belongs to the destination component, even with a different parent.
    if (parent != &record) {
        r.parent = parent;
        if (parent && record.yields && !plots.empty())
            r.area.emplace(*parent, record.yields->rules, plots);
        else
            r.area.reset();
        record.EditTrade().resources = r.area ? &r : nullptr;
        record.growth.amenities.area = r.area ? &*r.area : nullptr;
    }
    if (r.area) r.area->improvements = rules;
    if (v.number <= 2) {
        for (auto n = take<Hash>(in); n; --n) {
            take<Hash>(in);
            for (auto count = v.number == 2 ? take<Hash>(in) : 1u; count; --count) take(in);
        }
    }
    v.since(4, r.harvest_bonus);
    if (v.number >= 9) read_array(in, yields, r.by_count.values);
    if (v.number >= 10) read_array(in, yields, r.by_type.values);
    v.since(5, r.extra);
    v.since(7, r.diversity_bonus);
    v.since(5, record.growth.amenities.extra_per_local_luxury);
    r.terrain_modifiers.resize(terrains.size());
    if (v.number >= 6) read_array(in, terrains, r.terrain_modifiers);
    r.specific_modifiers.resize(resources.size());
    if (v.number >= 8) read_array(in, resources, r.specific_modifiers);
    return in;
}

// Linux XP2 RVA 0x2862690
Out& CityStream::Write(Out& out, const Relics::Slot& row) const {
    return put(out, 10, row.type, row.work);
}

// Linux XP2 RVA 0x28626d0
In& CityStream::Read(In& in, Relics::Slot& row) const {
    const auto version = take(in);
    get(in, row.type);
    if (version <= 4) take(in);
    get(in, row.work);
    if (version <= 5) row.work = -1;
    return in;
}

// Linux XP2 RVA 0x2862740
Out& CityStream::Write(Out& out, const FeatureAdjustment& row) const {
    return put(out, 10, hash(production.features, row.feature), row.yield, row.amount);
}

// Linux XP2 RVA 0x2862790
In& CityStream::Read(In& in, FeatureAdjustment& row) const {
    take(in);
    row.feature = index(in, production.features);
    return get(in, row.yield, row.amount);
}

// Only the current XP2 writer format is supported. The simulation
// never resolves names or evaluates the arguments.
// Linux XP2 RVA 0x2d4e3c0
Out& MessageStream::WriteText(Out& out, const SavedText& text, unsigned depth) {
    if (depth > 64 || text.arguments.size() > UINT8_MAX) throw std::invalid_argument("city name arguments");
    put(out, UINT32_MAX, std::uint8_t{1});
    MessageStream::WriteString(out, text.key);
    put(out, std::uint8_t(text.arguments.size()));
    for (const auto& arg : text.arguments) {
        put(out, std::uint8_t(arg.value.index()));
        std::visit([&]<typename T>(const T& value) {
            if constexpr (std::is_same_v<T, SavedText>) WriteText(out, value, depth + 1);
            else if constexpr (sizeof(T) == 8) put(out, Hash(value), Hash(std::uint64_t(value) >> 32));
            else if constexpr (!std::is_same_v<T, std::monostate>) put(out, value);
        }, arg.value);
    }
    const auto named = std::ranges::count_if(text.arguments, [](const auto& a) { return !a.name.empty(); });
    put(out, std::uint8_t(named));
    for (Hash i = 0; i < text.arguments.size(); ++i) {
        if (text.arguments[i].name.empty()) continue;
        put(out, i, std::uint8_t{1});
        MessageStream::WriteString(out, text.arguments[i].name);
    }
    return out;
}

// Linux XP2 RVA 0x2d4e6e0
In& MessageStream::ReadText(In& in, SavedText& text, unsigned depth) {
    if (depth > 64 || take<Hash>(in) != UINT32_MAX || take<std::uint8_t>(in) != 1)
        throw std::runtime_error("unsupported city name format");
    text = {};
    MessageStream::ReadString(in, text.key);
    const auto wide = [&] {
        const auto lo = take<Hash>(in);
        return lo | (std::uint64_t(take<Hash>(in)) << 32);
    };
    for (auto n = take<std::uint8_t>(in); n; --n) {
        auto& value = text.arguments.emplace_back().value;
        switch (take<std::uint8_t>(in)) {
        case 0: break;
        case 1: value = take<Id>(in); break;
        case 2: value = std::int64_t(wide()); break;
        case 3: value = take<Hash>(in); break;
        case 4: value = wide(); break;
        case 5: ReadText(in, value.emplace<SavedText>(), depth + 1); break;
        default: throw std::runtime_error("unsupported city name argument");
        }
    }
    for (auto n = take<std::uint8_t>(in); n; --n) {
        const auto i = take<Hash>(in);
        if (i >= text.arguments.size() || take<std::uint8_t>(in) != 1 || !text.arguments[i].name.empty())
            throw std::runtime_error("invalid named argument");
        MessageStream::ReadString(in, text.arguments[i].name);
    }
    return in;
}

Out& CityStream::Write(Out& out, const SavedText& text, unsigned depth) const {
    return MessageStream::WriteText(out, text, depth);
}

In& CityStream::Read(In& in, SavedText& text, unsigned depth) const {
    return MessageStream::ReadText(in, text, depth);
}

// Linux XP2 RVA 0x28627e0
Out& CityStream::Write(Out& out, const BuildingName& row) const {
    put(out, 10);
    Serialization::WriteIndexToHash(out, row.building, production.buildings);
    return Write(out, row.text);
}

// Linux XP2 RVA 0x2862820
In& CityStream::Read(In& in, BuildingName& row) const {
    take(in);
    row.building = Serialization::ReadHashToIndex(in, production.buildings);
    return Read(in, row.text);
}

// Linux XP2 RVA 0x2868a60
Out& CityStream::Write(Out& out, const std::vector<BuildingName>& names) const {
    write_rows(out, *this, names);
    return out;
}

// Linux XP2 RVA 0x286b1a0
In& CityStream::Read(In& in, std::vector<BuildingName>& names) const {
    names.clear();
    for (auto n = take<Hash>(in); n; --n) Read(in, names.emplace_back());
    return in;
}

// Linux XP2 RVA 0x2862860
Out& CityStream::WriteBuildings(Out& out, const State& state) const {
    const auto& b = state.record.buildings;
    const auto& y = state.record.yields.value();
    const auto& types = production.buildings;
    put(out, 10);
    write_array(out, types.rows, b.entries, &CityBuilding::location);
    write_array(out, types.rows, b.entries, &CityBuilding::pillaged);
    write_array(out, types.rows, b.entries, &CityBuilding::era_created);
    write_array(out, types.rows, b.entries, &CityBuilding::units_supported);
    for (const auto* rows : {&y.modifiers, &y.adjustments, &y.city_states}) {
        write_list(out, *rows, [&](const BuildingAdjustment& row) {
            Serialization::WriteIndexToHash(out, row.building, types);
            put(out, hash(yields, row.yield), row.amount);
        });
    }
    write_list(out, y.wonder_changes, [&](const PlotYield::Change& row) {
        put(out, hash(yields, row.yield), row.amount);
    });
    write_list(out, state.works.works, [&](const GameCore::City::GreatWorkBuilding& row) {
        Serialization::WriteIndexToHash(out, row.building, types);
        write_rows(out, *this, row.slots);
    });
    write_list(out, state.works.extra, [&](const Relics::Extra& row) {
        Serialization::WriteIndexToHash(out, row.building, types);
        put(out, row.slot, row.count);
    });
    write_rows(out, *this, y.features);
    return Write(out, b.names);
}

// Linux XP2 RVA 0x2862c70
In& CityStream::ReadBuildings(In& in, State& state) const {
    auto& b = state.record.buildings;
    auto& y = state.record.yields.value();
    auto& slots = state.works;
    const auto& types = production.buildings;
    b.Reset(types.rows.size(), prerequisites, &y, &slots);
    const auto version = take(in);
    read_array(in, types.rows, b.entries, &CityBuilding::location);
    read_array(in, types.rows, b.entries, &CityBuilding::pillaged);
    if (version >= 7) read_array(in, types.rows, b.entries, &CityBuilding::era_created);
    if (version >= 3) read_array(in, types.rows, b.entries, &CityBuilding::units_supported);
    else for (auto& entry : b.entries) entry.units_supported = -1;
    for (auto* rows : {&y.modifiers, &y.adjustments, &y.city_states}) {
        if (rows == &y.city_states && version < 8) break;
        for (auto n = take<Hash>(in); n; --n) {
            BuildingAdjustment row{Serialization::ReadHashToIndex(in, types), index(in, yields), take(in)};
            if (row.building != -1 && row.yield != -1) rows->push_back(row);
        }
    }
    if (version >= 4) read_list(in, y.wonder_changes, [&] {
        return PlotYield::Change{index(in, yields), take(in)};
    });
    if (version >= 2) {
        for (auto n = take<Hash>(in); n; --n) {
            GameCore::City::GreatWorkBuilding row{Serialization::ReadHashToIndex(in, types)};
            read_rows(in, *this, row.slots);
            if (row.building == -1) continue;
            for (const auto& slot : row.slots) slots.city.great_works += slot.work != -1;
            slots.works.push_back(std::move(row));
        }
    }
    if (version >= 5) {
        slots.extra.clear();
        for (auto n = take<Hash>(in); n; --n) {
            Relics::Extra row{Serialization::ReadHashToIndex(in, types), take(in), take(in)};
            if (row.building != -1) slots.extra.push_back(row);
        }
    }
    if (version >= 9) read_rows(in, *this, y.features);
    if (version >= 10) Read(in, b.names);
    return in;
}

// Linux XP2 RVA 0x2871980
Out& CityStream::Write(Out& out, const GameCore::City::Combat& c) const {
    return put(out, 7, c.outer_strength, c.inner_strength, c.ranged_modifier, c.siege_protection,
               c.anti_air, c.city_bonus, c.friendly_bonus, c.attack_range_modifier, c.hit_points_modifier);
}

// Linux XP2 RVA 0x2871a10
In& CityStream::Read(In& in, GameCore::City::Combat& c) const {
    Version v(in);
    get(in, c.outer_strength, c.inner_strength, c.ranged_modifier);
    v.since(2, c.siege_protection);
    v.since(3, c.anti_air);
    v.since(4, c.city_bonus);
    v.since(5, c.friendly_bonus);
    v.since(6, c.attack_range_modifier);
    v.since(7, c.hit_points_modifier);
    return in;
}

namespace {
using CityTrade = GameCore::City::Trade;
constexpr struct {
    Id first;
    eastl::vector<GameCore::FixedPoint> CityTrade::*field;
} trade_rates[]{
    {10, &CityTrade::m_axFlatYieldBonusToOthersForDomestic},
    {4, &CityTrade::m_axFlatYieldBonusToOthers},
    {4, &CityTrade::m_axFlatYieldBonusFromOthers},
    {5, &CityTrade::m_axYieldPerLocalBonusResourceForDomestic},
    {5, &CityTrade::m_axYieldPerLocalBonusResourceForInternational},
    {6, &CityTrade::m_axYieldPerDestinationLuxuryResourceForInternational},
    {7, &CityTrade::m_axYieldPerDestinationStrategicResourceForDomestic},
    {7, &CityTrade::m_axYieldPerDestinationStrategicResourceForInternational},
    {8, &CityTrade::m_axFlatYieldBonusForDomestic},
    {8, &CityTrade::m_axFlatYieldBonusForInternational},
    {9, &CityTrade::m_axYieldFromForeignRoutesPassingThrough},
    {11, &CityTrade::m_axYieldPerLocalLuxuryResourceForInternational},
    {11, &CityTrade::m_axYieldPerLocalStrategicResourceForInternational},
    {12, &CityTrade::m_axYieldPerMajorTradePartner},
};
} // namespace

// Linux XP2 RVA 0x28c71e0
Out& CityStream::Write(Out& out, const GameCore::City::Trade& t) const {
    put(out, 12);
    write_list(out, t.m_vbConstructedTradingPosts, [&](bool post) { put(out, post); });
    put(out, t.m_iNumForeignRoutesPassingThrough);
    for (const auto& rate : trade_rates) write_array(out, yields, t.*rate.field, &GameCore::FixedPoint::raw);
    return out;
}

// Linux XP2 RVA 0x28c73f0
In& CityStream::Read(In& in, GameCore::City::Trade& t) const {
    t.InitializeLists(Id(yields.size()));
    Version v(in);
    if (v.number >= 2) {
        t.m_vbConstructedTradingPosts.resize(take<Hash>(in));
        for (auto& post : t.m_vbConstructedTradingPosts) post = take<bool>(in);
    }
    v.since(3, t.m_iNumForeignRoutesPassingThrough);
    for (const auto& [first, field] : trade_rates) {
        if (v.number >= first) read_array(in, yields, t.*field, &GameCore::FixedPoint::raw);
        else for (auto& value : t.*field) value = 0;
    }
    return in;
}

// Linux XP2 RVA 0x2872120
Out& CityStream::Write(Out& out, const GameCore::City::PlayerIdentityPresence& p) const {
    return put(out, 14, p.ePlayer, p.xIdentityTotal.raw, p.bRejectedCity);
}

// Linux XP2 RVA 0x2872170
In& CityStream::Read(In& in, GameCore::City::PlayerIdentityPresence& p) const {
    Version v(in);
    get(in, p.ePlayer);
    if (v.number <= 5) {
        const auto amount = take<Hash>(in);
        take(in);
        p.xIdentityTotal.raw = Id(amount * 20 * 256);
    } else get(in, p.xIdentityTotal.raw);
    v.since(14, p.bRejectedCity);
    return in;
}

// Linux XP2 RVA 0x2872220
Out& CityStream::Write(Out& out, const GameCore::City::CulturalIdentity& c) const {
    put(out, 14, c.loyalty_q8, c.last_change_q8);
    write_rows(out, *this, c.accumulated);
    return put(out, c.trend, c.turns, c.transfer_player, c.age_q8, c.governor_domestic_q8,
               c.governor_foreign_q8, c.pressure_modifier_q8, c.last_loss_notification,
               c.martial_law_target, c.always_loyal, c.per_turn_q8, hash(loyalty, c.cached_level), c.extra_citizen_q8);
}

// Linux XP2 RVA 0x2872340
In& CityStream::Read(In& in, GameCore::City::CulturalIdentity& c) const {
    Version v(in);
    v.since(6, c.loyalty_q8, 100 * 256);
    v.since(11, c.last_change_q8);
    read_rows(in, *this, c.accumulated);
    v.since(2, c.trend, Identity::Trend::steady);
    v.since(2, c.turns, -1);
    v.since(5, c.transfer_player, -1);
    v.since(3, c.age_q8);
    v.since(9, c.governor_domestic_q8);
    v.since(9, c.governor_foreign_q8);
    v.since(6, c.pressure_modifier_q8);
    v.since(4, c.last_loss_notification, INT32_MIN);
    v.since(7, c.martial_law_target, -1);
    v.since(8, c.always_loyal);
    v.since(10, c.per_turn_q8);
    c.cached_level = v.number >= 12 ? index(in, loyalty) : -1;
    v.since(13, c.extra_citizen_q8);
    return in;
}

// Linux XP2 RVA 0x28bdf70
Out& CityStream::Write(Out& out, const GameCore::City::FreePowerSource& r) const {
    return put(out, 10, r.amount_q8, r.type, r.count, r.plot);
}

// Linux XP2 RVA 0x28bdfd0
In& CityStream::Read(In& in, GameCore::City::FreePowerSource& r) const {
    Version v(in);
    get(in, r.amount_q8, r.type);
    v.since(7, r.count);
    v.since(9, r.plot, PlotCoord::Default());
    return in;
}

// Linux XP2 RVA 0x28be070
Out& CityStream::Write(Out& out, const GameCore::City::TemporaryPowerSource& r) const {
    return put(out, 10, r.amount_q8, hash(resources, r.resource), component(r.generator));
}

// Linux XP2 RVA 0x28be0c0
In& CityStream::Read(In& in, GameCore::City::TemporaryPowerSource& r) const {
    const auto version = take(in);
    get(in, r.amount_q8);
    r.resource = index(in, resources);
    if (version >= 7) r.generator = city_key(in);
    return in;
}

// Linux XP2 RVA 0x28be120
Out& CityStream::Write(Out& out, const GameCore::City::RequiredPowerSource& r) const {
    put(out, 10, r.amount_q8);
    Serialization::WriteIndexToHash(out, r.building, production.buildings);
    Serialization::WriteIndexToHash(out, r.project, production.projects);
    return out;
}

// Linux XP2 RVA 0x28be170
In& CityStream::Read(In& in, GameCore::City::RequiredPowerSource& r) const {
    take(in);
    get(in, r.amount_q8);
    r.building = Serialization::ReadHashToIndex(in, production.buildings);
    r.project = Serialization::ReadHashToIndex(in, production.projects);
    return in;
}

// Linux XP2 RVA 0x28be1c0
Out& CityStream::Write(Out& out, const GameCore::City::GeneratedPowerSource& r) const {
    return put(out, 10, r.amount_q8, hash(resources, r.resource), r.fuel_q8, component(r.recipient), r.plot);
}

// Linux XP2 RVA 0x28be220
In& CityStream::Read(In& in, GameCore::City::GeneratedPowerSource& r) const {
    Version v(in);
    get(in, r.amount_q8);
    r.resource = index(in, resources);
    v.since(9, r.fuel_q8);
    r.recipient = city_key(in);
    v.since(9, r.plot, PlotCoord::Default());
    return in;
}

// Linux XP2 RVA 0x28be2d0
Out& CityStream::Write(Out& out, const GameCore::City::Power& p) const {
    put(out, 10, p.m_xFreePower.raw, p.m_xTemporaryPower.raw, p.m_xRequiredPowerTotal.raw, p.m_xRequiredPowerFromModifiers.raw,
        p.ever_powered, p.last_notification_turn);
    write_rows(out, *this, p.free_sources);
    write_rows(out, *this, p.temporary_sources);
    write_rows(out, *this, p.sources);
    write_rows(out, *this, p.generated_sources);
    return put(out, p.free_percent);
}

// Linux XP2 RVA 0x28be390
In& CityStream::Read(In& in, GameCore::City::Power& p) const {
    p.InitializeLists();
    Version v(in);
    get(in, p.m_xFreePower.raw, p.m_xTemporaryPower.raw);
    v.since(2, p.m_xRequiredPowerTotal.raw);
    v.since(3, p.m_xRequiredPowerFromModifiers.raw);
    v.since(4, p.ever_powered);
    v.since(5, p.last_notification_turn);
    if (v.number >= 6) {
        read_rows(in, *this, p.free_sources, 0, -1, 0, PlotCoord::Default());
        read_rows(in, *this, p.temporary_sources, 0, -1, WorkerCityID{-1, UINT32_MAX});
        read_rows(in, *this, p.sources, 0, -1, -1);
    }
    if (v.number >= 8)
        read_rows(in, *this, p.generated_sources, 0, -1, 0, WorkerCityID{-1, UINT32_MAX}, PlotCoord::Default());
    v.since(10, p.free_percent);
    return in;
}

// Linux XP2 RVA 0x2891fc0
void CityStream::ResetCache(CityYields& y) const {
    y.cache.assign(yields.size(), std::nullopt);
}

// Linux XP2 RVA 0x2890f30
Out& CityStream::Write(Out& out, const State& state) const {
    const auto& r = state.record;
    const auto& c = r.identity;
    const auto& a = state.transfer.activation;
    const auto& y = r.yields.value();
    const auto& p = r.plot_state;
    put(out, city_version, r.key.id, c.location, r.key.owner, c.original_owner, c.owner_before_occupation,
        c.liberator, r.city_build_ai_id, r.city.population, c.capital, r.original_capital, r.transfer,
        a.just_conquered_from, a.just_rebelled_from, r.last_barbarian_invasion, c.occupied);
    for (auto penalty : r.last_warmonger_penalty) put(out, penalty);
    put(out, r.city.m_iProductionUnitChanges, r.city.m_iProductionBuildingChanges,
        r.city.m_iProductionDistrictChanges, r.wonder_envoys,
        r.IsDelayedDeath(), state.transfer.transferring);

    const auto effect = [&](auto field) { write_array(out, yields, y.effects, field); };
    effect(&CityYieldEffects::modifier_percent);
    effect(&CityYieldEffects::follower_percent);
    effect(&CityYieldEffects::per_title_percent_q8);
    effect(&CityYieldEffects::change);
    effect(&CityYieldEffects::per_district);
    effect(&CityYieldEffects::extra_per_population_q8);
    effect(&CityYieldEffects::regional_stacking);
    write_array(out, yields, r.per_unit);
    write_array(out, yields, r.per_building);
    write_array(out, yields, r.per_wonder);
    write_array(out, yields, r.per_terrain_class);
    effect(&CityYieldEffects::project_q8);
    effect(&CityYieldEffects::from_faith_percent);
    write_rows(out, *this, y.happiness_modifiers);
    write_rows(out, *this, p.terrain_modifiers);
    write_rows(out, *this, p.valid_terrains);
    write_rows(out, *this, p.class_modifiers);
    put(out, y.project, r.growth.housing.housing_per_district);
    write_rows(out, *this, p.dynamic_adjacency);
    write_rows(out, *this, y.terrain_yields);
    put(out, r.max_unit_level, r.unit_experience_q8, r.turn.combat.attacks_per_turn,
        r.great_person_bonus_percent, r.settler_consume_pop);
    write_array(out, yields, p.per_flood);
    put(out, r.espionage_defense, r.turn.project_production, r.prevent_bypass, r.prevent_melee);
    Write(out, r.name);
    if (write_map) write_map(out, MapKind::attributes, r);
    else MessageStream::WriteAttributes(out, r.attributes, r.attribute_arrays);

    Write(out, r.districts);
    Write(out, r.citizens);
    WriteCulture(out, state);
    Write(out, r.gold);
    WriteGrowth(out, state);
    Write(out, r.faith);
    WriteResources(out, r);
    production.Write(out, r.queue);
    WriteBuildings(out, state);
    Write(out, r.turn.combat);
    Write(out, r.GetTrade());
    Write(out, c);
    Write(out, r.turn.power);
    if (write_map) write_map(out, MapKind::properties, r);
    else MessageStream::WriteProperties(out, r.properties, MessageStream::PropertyKeys::names, property_names);
    put(out, r.controller_id, r.founded);
    write_list(out, p.allowed_improvements, [&](Id type) { put(out, hash(improvements, type)); });
    write_list(out, r.population_unit_created, [&](Id amount) { put(out, amount); });
    effect(&CityYieldEffects::powered_row_bonus);
    return out;
}

// FAutoArchive::load (Civ6 VA 0x3c45a9a) reads the header and walks registered
// variables. This order differs from the versioned city save stream. Cultural
// identity has its own archive, separate from these 73 variables.
void CityStream::LoadArchive(In& in, State& state) const {
    auto& r = state.record;
    auto& c = r.identity;
    auto& a = state.transfer.activation;
    auto& y = r.yields.value();
    auto& p = r.plot_state;
    auto& header = r.GetAutoArchive().getHeader();
    const auto encoded = take<GameCore::Player::ComponentID>(in);
    const auto priority = take<std::uint8_t>(in);
    std::string type;
    Read(in, type);
    const auto id = take<Hash>(in);
    const auto location = take<PlotCoord>(in);
    const auto owner = take<Id>(in);
    if (owner != r.key.owner || (id & 0xffff) != (r.key.id & 0xffff) || id == UINT32_MAX || type != "City")
        throw std::invalid_argument("city archive differs from requested roster entry");
    header.m_id = encoded.GetBits();
    header.m_priority = priority;
    r.key.id = id;
    c.location = r.view.location = location;
    c.owner = a.owner = owner;
    p.key = r.EditTrade().key = r.key;
    const auto* center = location.IsValid() ? production.map.GetPlot(location) : nullptr;
    p.center = r.EditTrade().plot = center ? center->index : -1;
    get(in, c.original_owner);
    if (read_map) {
        read_map(in, MapKind::attributes, r);
        read_map(in, MapKind::properties, r);
    } else {
        MessageStream::ReadAttributes(in, r.attributes, r.attribute_arrays);
        MessageStream::ReadProperties(in, r.properties, property_names);
    }
    get(in, r.queue.effects.delayed_death, c.owner_before_occupation, c.liberator, r.city_build_ai_id,
        r.city.population, c.capital, r.original_capital, state.transfer.transferring, r.transfer,
        a.just_conquered_from, a.just_rebelled_from, r.last_barbarian_invasion, c.occupied);
    y.capital = c.capital;
    r.growth.amenities.city_id = id;
    for (auto& penalty : r.last_warmonger_penalty) get(in, penalty);
    get(in, r.city.m_iProductionUnitChanges, r.city.m_iProductionBuildingChanges,
        r.city.m_iProductionDistrictChanges, r.wonder_envoys);
    const auto effect = [&](auto field) { read_array(in, yields, y.effects, field); };
    effect(&CityYieldEffects::modifier_percent);
    effect(&CityYieldEffects::follower_percent);
    effect(&CityYieldEffects::per_title_percent_q8);
    effect(&CityYieldEffects::change);
    effect(&CityYieldEffects::per_district);
    read_array(in, yields, r.per_unit);
    read_array(in, yields, r.per_building);
    read_array(in, yields, r.per_wonder);
    effect(&CityYieldEffects::from_faith_percent);
    read_array(in, yields, r.per_terrain_class);
    effect(&CityYieldEffects::extra_per_population_q8);
    effect(&CityYieldEffects::regional_stacking);
    effect(&CityYieldEffects::project_q8);
    read_rows(in, *this, y.happiness_modifiers);
    read_rows(in, *this, p.terrain_modifiers);
    read_rows(in, *this, p.valid_terrains);
    read_rows(in, *this, p.class_modifiers);
    get(in, y.project, r.growth.housing.housing_per_district);
    read_rows(in, *this, p.dynamic_adjacency);
    read_rows(in, *this, y.terrain_yields);
    get(in, r.max_unit_level, r.unit_experience_q8);
    Read(in, r.name);
    Read(in, r.gold);
    ReadGrowth(in, state);
    Read(in, r.turn.combat);
    Read(in, r.faith);
    c.majority_religion = r.faith.majority;
    Read(in, r.districts);
    ReadCulture(in, state);
    LoadCitizens(in, r.citizens);
    ReadBuildings(in, state);
    ReadResources(in, r);
    Read(in, r.EditTrade());
    y.trade = &r.GetTrade();
    production.Read(in, r.queue);
    get(in, r.controller_id, r.founded, r.turn.combat.attacks_per_turn, r.great_person_bonus_percent,
        r.settler_consume_pop);
    read_array(in, yields, p.per_flood);
    read_list(in, p.allowed_improvements, [&] { return index(in, improvements); });
    read_list(in, r.population_unit_created, [&] { return take(in); });
    effect(&CityYieldEffects::powered_row_bonus);
    get(in, r.espionage_defense, r.turn.project_production, r.prevent_bypass, r.prevent_melee);
    Read(in, r.turn.power);
    ResetCache(y);
}

// Linux XP2 RVA 0x28913c0
In& CityStream::Read(In& in, State& state) const {
    auto& r = state.record;
    auto& c = r.identity;
    auto& a = state.transfer.activation;
    auto& y = r.yields.value();
    auto& p = r.plot_state;
    Version v(in);
    get(in, r.key.id, c.location, r.key.owner, c.original_owner);
    // The native children use their parent directly. Keep the local copied
    // keys current, deferring the archive ID and yield cache until the tail.
    c.owner = a.owner = r.key.owner;
    p.key = r.EditTrade().key = r.key;
    r.view.location = c.location;
    const auto* center = c.location.IsValid() ? production.map.GetPlot(c.location) : nullptr;
    p.center = r.EditTrade().plot = center ? center->index : -1;
    v.since(5, c.owner_before_occupation, r.key.owner);
    v.since(31, c.liberator, -1);
    get(in, r.city_build_ai_id, r.city.population, c.capital);
    y.capital = c.capital;
    r.growth.amenities.city_id = r.key.id;
    v.since(3, r.original_capital);
    v.since(28, r.transfer);
    if (v.number >= 6) get(in, a.just_conquered_from);
    else if (v.number >= 2) {
        take<bool>(in);
        a.just_conquered_from = -1;
    }
    v.since(29, a.just_rebelled_from, -1);
    v.since(9, r.last_barbarian_invasion, -1);
    v.since(4, c.occupied);
    if (v.number >= 43) {
        for (auto& penalty : r.last_warmonger_penalty) get(in, penalty);
    } else if (v.number >= 13) r.last_warmonger_penalty.fill(take(in));
    v.since(7, r.city.m_iProductionUnitChanges);
    v.since(7, r.city.m_iProductionBuildingChanges);
    v.since(7, r.city.m_iProductionDistrictChanges);
    v.since(14, r.wonder_envoys);
    get(in, r.queue.effects.delayed_death);
    if (v.number >= 12) get(in, state.transfer.transferring);
    if (v.number >= 37 && v.number <= 44) {
        std::vector<Id> discarded;
        read_array(in, yields, discarded);
    }

    const auto effect = [&](Id first, auto field) {
        if (v.number >= first) read_array(in, yields, y.effects, field);
        else for (auto& row : y.effects) row.*field = 0;
    };
    const auto amounts = [&](Id first, auto& array) {
        if (v.number >= first) read_array(in, yields, array);
        else array.assign(yields.size(), 0);
    };
    read_array(in, yields, y.effects, &CityYieldEffects::modifier_percent);
    read_array(in, yields, y.effects, &CityYieldEffects::follower_percent);
    effect(34, &CityYieldEffects::per_title_percent_q8);
    read_array(in, yields, y.effects, &CityYieldEffects::change);
    read_array(in, yields, y.effects, &CityYieldEffects::per_district);
    if (v.number >= 21 && v.number < 30) {
        std::vector<Id> whole;
        read_array(in, yields, whole);
        for (std::size_t i = 0; i < whole.size(); ++i)
            y.effects[i].extra_per_population_q8 = Id(Hash(whole[i]) << 8);
    } else effect(30, &CityYieldEffects::extra_per_population_q8);
    effect(26, &CityYieldEffects::regional_stacking);
    amounts(16, r.per_unit);
    amounts(47, r.per_building);
    amounts(47, r.per_wonder);
    amounts(41, r.per_terrain_class);
    effect(10, &CityYieldEffects::project_q8);
    effect(49, &CityYieldEffects::from_faith_percent);
    if (v.number >= 19) read_rows(in, *this, y.happiness_modifiers);
    if (v.number >= 40) read_rows(in, *this, p.terrain_modifiers);
    if (v.number >= 42) read_rows(in, *this, p.valid_terrains);
    if (v.number >= 44) read_rows(in, *this, p.class_modifiers);
    v.since(11, y.project, UINT32_MAX);
    v.since(20, r.growth.housing.housing_per_district);
    read_rows(in, *this, p.dynamic_adjacency);
    if (v.number >= 50) read_rows(in, *this, y.terrain_yields);
    get(in, r.max_unit_level, r.unit_experience_q8);
    v.since(18, r.turn.combat.attacks_per_turn, 1);
    v.since(19, r.great_person_bonus_percent);
    v.since(23, r.settler_consume_pop, true);
    amounts(38, p.per_flood);
    v.since(25, r.espionage_defense);
    v.since(32, r.turn.project_production);
    v.since(48, r.prevent_bypass);
    v.since(48, r.prevent_melee);
    if (v.number == 33 || v.number == 34) take(in);
    Read(in, r.name);
    if (read_map) read_map(in, MapKind::attributes, r);
    else MessageStream::ReadAttributes(in, r.attributes, r.attribute_arrays);

    Read(in, r.districts);
    ReadCitizens(in, r);
    ReadCulture(in, state);
    Read(in, r.gold);
    ReadGrowth(in, state);
    Read(in, r.faith);
    c.majority_religion = r.faith.majority;
    ReadResources(in, r);
    production.Read(in, r.queue);
    ReadBuildings(in, state);
    Read(in, r.turn.combat);
    Read(in, r.EditTrade());
    y.trade = &r.GetTrade();
    if (v.number >= 17) Read(in, c);
    a.transfer_player = c.transfer_player;
    y.loyalty_q8 = c.loyalty_q8;
    if (v.number >= 36) Read(in, r.turn.power);
    if (read_map) read_map(in, MapKind::properties, r);
    else MessageStream::ReadProperties(in, r.properties, property_names);
    get(in, r.controller_id);
    v.since(8, r.founded);
    if (v.number >= 24) read_list(in, p.allowed_improvements, [&] { return index(in, improvements); });
    if (v.number >= 39) read_list(in, r.population_unit_created, [&] { return take(in); });
    effect(46, &CityYieldEffects::powered_row_bonus);
    r.archive.SetID(r.GetComponentID().GetBits());
    ResetCache(y);
    return in;
}

} // namespace Simulation
