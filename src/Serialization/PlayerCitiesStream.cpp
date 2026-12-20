#include "GameCore/Player/Districts/Production.hpp"
#include "Serialization/Hash.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Player/Religion.hpp"
#include "Simulation/FoundCity/CityConstruction.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/City/Districts/Production.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "Serialization/PlayerCitiesStream.hpp"

#include "GameCore/Game/Eras.hpp"
#include "Serialization/MessageStream.hpp"
#include "GameEffects/Effects/Resources.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"

#include "Serialization/RecycledStream.hpp"

#include <algorithm>
#include <stdexcept>

namespace Simulation::FoundCity {

// Linux XP2 RVA 0x2a5d340
Hash Player::Capacity() const { return cities.Slots().Capacity(); }

// Linux XP2 RVA 0x1fcda40
Hash Player::Size() const { return Hash(cities.size()); }

// Linux XP2 RVA 0x2a5d3c0
Hash Player::FreeSize() const { return Capacity() - Size(); }

// Linux XP2 RVA 0x2a5d3e0
Hash Player::BeginFreeEntryIndex() const {
    return cities.Slots().FirstFree();
}

// Linux XP2 RVA 0x2a5d3f0
Hash Player::NextFreeEntryIndex(Hash index) const {
    return cities.Slots().NextFree(index);
}

// Linux XP2 RVA 0x20bcfd0
Id Player::GetLastIndex() const { return Id(cities.Slots().LastIndex()); }

// Linux XP2 RVA 0x20bcfe0
const GameCore::City::Instance* Player::GetAtIndex(Id index) const {
    return cities.Slots().GetAtIndex(index);
}

// Linux XP2 RVA 0x2a5d350
const GameCore::City::Instance* Player::BeginIndex(Id& cursor) const {
    cursor = 0;
    return NextIndex(cursor);
}

// Linux XP2 RVA 0x2a5d360
const GameCore::City::Instance* Player::NextIndex(Id& cursor) const {
    while (cursor <= GetLastIndex()) {
        if (const auto* city = GetAtIndex(cursor++)) return city;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2a5d420
void Player::Destroy() {
    CityTransfer::CityRules::Clear(*this);
    cities.Slots().Destroy();
}

// Linux XP2 RVA 0x2a5d480
void Player::Reserve(Hash count) {
    cities.Slots().Reserve(count);
}

void Player::RefreshQueues() {
    if (!production) return;
    queues.clear();
    for (auto& city : cities.Native()) queues.push_back(&city.queue);
    production->cities = queues;
}

// Only the slot participates in the lookup. Unlike Add, this does not advance
// the serial. The body reader supplies the full ID after construction.
// Linux XP2 RVA 0x2a5c950
GameCore::City::Instance* Player::AddAt(Hash id, const GameCore::Player::Religion& faith, const CityConstruction& context) {
    auto& slots = cities.Slots();
    if (auto* existing = slots.Find(id & 0xffff)) return existing;
    auto* city = slots.AddAt(id, WorkerCityID{faith.id, id}, faith, context);
    RefreshQueues();
    return city;
}

// Linux XP2 RVA 0x2a59790
GameCore::City::Instance* Player::CreateAt(Hash id, const GameCore::Player::Religion& faith, const CityConstruction& context) {
    return AddAt(id, faith, context);
}

} // namespace Simulation::FoundCity

namespace Simulation {
namespace {
using Initialization::Id;
using Initialization::Hash;
using Initialization::none;
namespace wire = MessageStream;
constexpr Hash max_slots = 0x10000, container_version = 0x10001;

template<class T>
T take(std::istream& in) {
    T value;
    wire::Read(in, value);
    return value;
}

void check_slot(std::vector<bool>& used, Hash slot) {
    if (slot >= used.size() || used[slot]) throw std::invalid_argument("invalid or duplicate city slot");
    used[slot] = true;
}

void check_capacity(Hash capacity, Hash count) {
    if (capacity > max_slots || (capacity & 7) || count > capacity)
        throw std::invalid_argument("invalid city capacity");
}

struct Bindings {
    CityTransfer::BuildingOverrides& overrides;
    GameCore::City::Placement& world = overrides.world.cities;
    GameCore::Player::Instance& player = world.grants.game.players.at(overrides.owner);
    FoundCity::Player& roster = world.players.at(overrides.owner);
    CityTransfer::CityRules& rules = overrides.world.city_rules.at(overrides.owner);

    explicit Bindings(CityTransfer::BuildingOverrides& source) : overrides(source) {
        if (player.id != overrides.owner || roster.owner != &player || !rules.buildings || !player.districts)
            throw std::logic_error("missing city roster or production bindings");
    }
};

void write_count(std::ostream& out, std::size_t count) {
    if (count > UINT32_MAX) throw std::length_error("city sequence too large");
    wire::Write(out, Hash(count));
}

Id continent_index(CityStream::Hashes rows, Hash key) {
    if (key < rows.size()) return Id(key);
    const auto it = std::ranges::find(rows, key);
    return it == rows.end() ? -1 : Id(it - rows.begin());
}

void write_types(std::ostream& out, const auto& types, const std::vector<Id>& values) {
    write_count(out, values.size());
    for (Id index : values) Serialization::WriteIndexToHash(out, index, types);
}

void read_types(std::istream& in, const auto& types, std::vector<Id>& values) {
    values.clear();
    for (auto n = take<Hash>(in); n; --n) values.push_back(Serialization::ReadHashToIndex(in, types));
}
} // namespace

// Linux XP2 RVA 0x2a60200
std::ostream& PlayerCitiesStream::WritePair(std::ostream& out, const Pair& row) const {
    Serialization::WriteIndexToHash(out, row.first, city.production.buildings);
    Serialization::WriteIndexToHash(out, row.second, city.production.buildings);
    return out;
}

// Linux XP2 RVA 0x2a5ff90
std::istream& PlayerCitiesStream::ReadPair(std::istream& in, Pair& row) const {
    row.first = Serialization::ReadHashToIndex(in, city.production.buildings);
    row.second = Serialization::ReadHashToIndex(in, city.production.buildings);
    return in;
}

// Linux XP2 RVA 0x2a5b840
std::ostream& PlayerCitiesStream::WriteContainer(std::ostream& out) const {
    const Bindings b(overrides);
    auto& roster = b.roster;
    check_capacity(roster.Capacity(), roster.Size());
    const auto free = roster.cities.Slots().FreeIndices();
    if (free.size() != roster.FreeSize())
        throw std::invalid_argument("city free list does not match capacity");
    wire::Write(out, container_version);
    wire::Write(out, Hash{16});
    wire::Write(out, roster.Capacity());
    wire::Write(out, roster.Size());
    std::vector<bool> used(roster.Capacity());
    Id cursor;
    const auto* current = roster.BeginIndex(cursor);
    for (auto n = roster.Size(); n; --n) {
        const auto slot = Hash(cursor - 1);
        check_slot(used, slot);
        if (!current || (current->key.id & 0xffff) != slot || current->key.owner != overrides.owner)
            throw std::invalid_argument("city ID differs from roster");
        auto& r = roster.cities.at(current->key.id);
        // Saving an untouched city must not create a live transfer or slot record.
        auto& states = overrides.world.states.at(overrides.owner);
        auto it = states.find(r.key.id);
        CityTransfer::State empty;
        auto& transfer = it == states.end() ? empty : it->second;
        Relics::Buildings local{r.identity, r.buildings};
        const auto* production = r.queue.effects.buildings;
        auto& works = production && production->great_works ? *production->great_works :
                      transfer.works ? *transfer.works : local;
        CityStream::State state{r, transfer, works};
        wire::Write(out, Id(slot));
        city.Write(out, state);
        current = roster.NextIndex(cursor);
    }
    wire::Write(out, roster.cities.Slots().Generation());
    wire::Write(out, roster.FreeSize());
    wire::Write(out, roster.BeginFreeEntryIndex());
    wire::Write(out, free.empty() ? none : free.back());
    for (auto slot : free) {
        check_slot(used, slot);
        wire::Write(out, slot);
    }
    return out;
}

namespace {
FoundCity::CityConstruction construction(const Bindings& b, const CityStream& city) {
    const auto& catalog = city.production;
    return {&b.world, b.world.yield_rules,
        {catalog.buildings.rows.size(), catalog.units.rows.size(), catalog.districts.rows.size(),
         catalog.projects.rows.size(), catalog.features.size()},
        city.prerequisites, city.yields.size(), b.overrides.world.rules.start};
}

void publish_cities(const Bindings& b) {
    auto& roster = b.roster;
    roster.production = b.rules.buildings;
    roster.RefreshQueues();
    b.player.city_order.clear();
    b.player.capital.reset();
    for (auto&& [id, r] : roster.cities) {
        b.player.city_order.push_back(Id(id));
        if (r.IsCapital()) b.player.capital = r.GetLocation();
        if (auto* rules = b.world.yield_rules) {
            auto& views = rules->cities;
            auto view = std::ranges::find(views, r.key, &PlotYield::CityState::key);
            if (view == views.end()) views.push_back(r.plot_state);
            else *view = r.plot_state;
        }
    }
    b.overrides.world.RefreshViews();
}

void load_city(std::istream& in, const PlayerCitiesStream& stream, const Bindings& b,
               GameCore::City::Instance& record, CityTransfer::State& transfer, bool archive = false) {
    auto* plots = b.world.yield_rules;
    if (!plots || &plots->map != &stream.city.production.map)
        throw std::logic_error("city load requires the live map and plot yield rules");
    if (!record.loaded) record.loaded = std::make_shared<FoundCity::LoadedCity>();
    auto& saved = *record.loaded;
    auto& effects = record.queue.effects;
    const auto* external = effects.buildings == &saved.production ? nullptr : effects.buildings;
    if (external && ((external->player && external->player != b.rules.buildings) ||
                     (external->city && external->city != &record) ||
                     (external->game && external->game != &b.world)))
        throw std::invalid_argument("building production belongs to another city or player");
    if (effects.districts && (&effects.districts->Roster() != b.player.districts ||
                              &effects.districts->Yields() != plots))
        throw std::invalid_argument("district production belongs to another player or map");
    auto* slots = external ? external->great_works : nullptr;
    if (slots && (&slots->city != &record.identity || &slots->buildings != &record.buildings))
        throw std::invalid_argument("Great Work slots belong to another city");
    if (!record.yields) record.yields.emplace(CityYields{record.city, record.citizens, record.queue,
                                                       *plots, record.plot_state});
    auto& rates = *record.yields;
    if (&rates.rules != plots) throw std::invalid_argument("city yield rules differ from map");
    rates.gold = &record.gold;
    rates.religion = &record.faith;
    record.gold.rates = &rates;
    FoundCity::BindResourcePlots(record, b.world.plots);
    if (!slots && !transfer.works)
        transfer.works.emplace(Relics::Buildings{record.identity, record.buildings});
    auto& works = slots ? *slots : *transfer.works;
    if (!external) {
        auto& production = saved.production;
        saved.completions.clear();
        saved.definitions.assign(b.overrides.definitions.begin(), b.overrides.definitions.end());
        saved.completions.reserve(saved.definitions.size());
        for (auto& row : saved.definitions) {
            auto& completion = saved.completions.emplace_back(record.buildings, b.world.game_era,
                                                             b.world.stats, row.rules.cost);
            completion.work = &saved.work;
            row.completion = &completion;
        }
        production.definitions = saved.definitions;
        production.slot_rules = b.overrides.world.culture ? &b.overrides.world.culture->rules : nullptr;
        production.player = b.rules.buildings;
        production.city = &record;
        production.game = &b.world;
        production.great_works = &works;
        production.major = record.view.owner.is_major;
        record.queue.effects.buildings = &production;
    }
    if (!effects.districts) {
        if (!saved.districts) saved.districts.emplace(GameCore::City::Districts{*b.player.districts, *plots, {}});
        effects.districts = &*saved.districts;
    }
    auto& districts = *effects.districts;
    // Fresh slots bound these in the constructor. A standalone slot can be
    // adopted by a live roster during a load. Bind it once without reordering
    // existing listeners when a matching slot is read again.
    if (!record.districts.world) record.districts.Initialize(record, b.world);
    record.growth.amenities.queue = &record.queue;
    auto& signals = b.world.grants.game.GetSignals();
    if (!record.events.parent) record.events.Initialize(record, signals);
    if (!record.subscriptions[0] && !record.subscriptions[1]) record.SubscribeToSignals(&signals);
    CityStream::State state{record, transfer, works};
    if (stream.tourism) {
        if (!saved.tourism || &saved.tourism->rules != stream.tourism || saved.tourism->buildings != &works)
            saved.tourism.emplace(Tourism::City{record, *stream.tourism, &works});
    }
    rates.great_work_source = stream.tourism ? &*saved.tourism : nullptr;
    if (archive) stream.city.LoadArchive(in, state);
    else stream.city.Read(in, state);
    if (!external) saved.production.city_id = record.key.id;
    saved.work.center = districts.center = record.plot_state.center;
    districts.districts.clear();
    record.plot_state.districts.clear();
    for (const auto id : record.districts.ids) {
        if (auto* work = record.districts.EditDistrictByID(id)) {
            districts.districts.push_back(work);
            record.plot_state.districts.push_back(&work->state);
        }
    }
    record.EditTrade().religion = &record.faith;
    if (Hash(districts.center) < b.world.plots.size())
        record.EditTrade().continent = record.identity.continent = b.world.plots[districts.center].continent;
    record.identity.trade_city = &record.GetTrade();
}

// These views point into city storage. Release only entries belonging to this
// player. RefreshViews rebinds the era, identity and religion lists on load.
void release_city_views(const Bindings& b) {
    auto& world = b.overrides.world;
    const auto owner = b.overrides.owner;
    if (world.eras) world.eras->players.at(owner).cities.clear();
    if (auto* rules = b.world.yield_rules)
        std::erase_if(rules->cities, [owner](const auto& view) { return view.key.owner == owner; });
    for (auto* players : {&world.loyalty, &world.inactive}) {
        for (auto& player : *players) {
            if (player.id == owner) player.capital = nullptr;
            for (auto& governor : player.governors)
                if (governor.assigned && governor.assigned->owner == owner) governor.assigned = nullptr;
        }
    }
}

// AddAt preserves the city object. Its full ID comes from the body, so move
// the transfer node without invalidating the borrowed Great Work storage.
void rekey_city(const Bindings& b, std::map<Hash, CityTransfer::State>& states,
                Hash previous, GameCore::City::Instance& city, bool live) {
    if (city.key.id == previous) return;
    if (states.contains(city.key.id)) throw std::invalid_argument("conflicting city transfer state");
    auto state = states.extract(previous);
    state.key() = city.key.id;
    states.insert(std::move(state));
    if (!live) return;
    auto& world = b.overrides.world;
    if (world.eras) world.eras->players.at(b.overrides.owner).cities.erase(Id(previous));
    for (auto& view : b.world.yield_rules->cities)
        if (view.key == WorkerCityID{b.overrides.owner, previous}) view.key = city.key;
}
} // namespace

// The outer ID selects the recycled slot. The first registered field supplies
// its generation independently of the archive header and allocation serial.
GameCore::City::Instance* PlayerCitiesStream::LoadArchive(Hash id, std::istream& in) const {
    const Bindings b(overrides);
    auto& roster = b.roster;
    const auto* previous = roster.GetAtIndex(Id(id & 0xffff));
    auto* record = roster.CreateAt(id, b.world.grants.State(overrides.owner).religion, construction(b, city));
    if (!record) return nullptr;
    auto& states = overrides.world.states.at(overrides.owner);
    const auto old = record->key;
    const auto archiveID = record->GetAutoArchive().GetID();
    try {
        load_city(in, *this, b, *record, states[old.id], true);
        rekey_city(b, states, old.id, *record, previous != nullptr);
    } catch (...) {
        if (!previous) {
            roster.Remove(id);
            states.erase(old.id);
        } else {
            // Keep the published slot reachable if a replacement payload ends early.
            record->key = record->plot_state.key = record->EditTrade().key = old;
            record->growth.amenities.city_id = old.id;
            record->GetAutoArchive().getHeader().m_id = archiveID;
        }
        throw;
    }
    publish_cities(b);
    return record;
}

// Linux XP2 RVA 0x2a5baa0
std::istream& PlayerCitiesStream::ReadContainer(std::istream& in) const {
    const Bindings b(overrides);
    auto& roster = b.roster;
    auto& world = overrides.world;
    auto& live_states = world.states.at(overrides.owner);
    const Hash version = take<Hash>(in);
    if (version > container_version) throw std::invalid_argument("unknown city container version");
    if (version >= max_slots && take<Hash>(in) != 16)
        throw std::invalid_argument("unsupported city slot width");
    const Hash capacity = version == container_version ? take<Hash>(in) : max_slots;
    check_capacity(capacity, 0);
    if (version == container_version && capacity != roster.Capacity()) {
        const bool occupied = roster.Size() != 0;
        if (occupied) release_city_views(b);
        roster.Destroy();
        live_states.clear();
        b.player.capital.reset();
        if (occupied) world.RefreshViews();
        roster.Reserve(capacity);
    }
    const Hash count = version < max_slots ? version : take<Hash>(in);
    check_capacity(capacity, count);
    if (version == container_version && count < roster.Size())
        throw std::invalid_argument("saved free list overlaps live cities");
    const bool reuse = roster.Size() != 0;
    FoundCity::Player staged;
    std::map<Hash, CityTransfer::State> staged_states;
    auto& next = reuse ? roster : staged;
    auto& states = reuse ? live_states : staged_states;
    if (!reuse) {
        next.Reserve(roster.Capacity());
        next.cities.Slots().RestoreFreeIndices(roster.cities.Slots().FreeIndices());
        next.cities.Slots().Generation() = roster.cities.Slots().Generation();
    }
    const auto context = construction(b, city);
    std::vector<bool> used(capacity);
    for (Hash n = 0; n < count; ++n) {
        const auto slot = take<Hash>(in);
        check_slot(used, slot);
        auto& r = *next.AddAt(slot, b.world.grants.State(overrides.owner).religion, context);
        const auto previous = r.key.id;
        load_city(in, *this, b, r, states[previous]);
        if (r.key.owner != overrides.owner || (r.key.id & 0xffff) != slot)
            throw std::invalid_argument("saved city differs from roster slot");
        rekey_city(b, states, previous, r, reuse);
    }
    if (version >= max_slots) next.cities.Slots().Generation() = RecycledStream::generation(in);
    if (version == container_version) {
        const auto links = RecycledStream::links(in, used, count, next.Size());
        next.cities.Slots().RestoreFreeIndices(links);
    }
    if (!reuse) {
        roster.cities.Slots().Swap(next.cities.Slots());
        live_states.swap(states);
    }
    publish_cities(b);
    for (auto& record : roster.cities.Native()) record.RestoreCityBuildAI();
    return in;
}

// Linux XP2 RVA 0x2a579d0
std::ostream& PlayerCitiesStream::Write(std::ostream& out) const {
    const Bindings b(overrides);
    const auto& buildings = *b.rules.buildings;
    wire::Write(out, Id{15});
    WriteContainer(out);
    wire::Write(out, b.roster.fresh_water_housing);
    wire::Write(out, buildings.urban_defenses);
    const auto continent = [&](Id value) {
        const auto i = continent_index(continents, Hash(value));
        wire::Write(out, i < 0 ? none : continents[i]);
    };
    continent(b.roster.home_continent);
    write_count(out, b.roster.continents.size());
    for (Id i : b.roster.continents) continent(i);
    wire::Write(out, b.roster.peak);
    wire::Write(out, b.roster.extra_off_continent);
    wire::Write(out, b.rules.population_after_conquest);
    write_types(out, city.production.buildings, buildings.banned);
    write_types(out, city.production.districts, b.player.districts->banned_districts);
    write_types(out, city.production.districts, buildings.district_bans);
    write_types(out, city.production.projects, b.rules.banned_projects);
    write_count(out, overrides.replacements.size());
    for (const auto& pair : overrides.replacements) WritePair(out, pair);
    return out;
}

// Linux XP2 RVA 0x2a57ac0
std::istream& PlayerCitiesStream::Read(std::istream& in) const {
    const Bindings b(overrides);
    auto& roster = b.roster;
    auto& buildings = *b.rules.buildings;
    const auto version = take<Id>(in);
    ReadContainer(in);
    roster.fresh_water_housing = version >= 3 && take<bool>(in);
    buildings.urban_defenses = version >= 6 ? take<Id>(in) : 0;
    const auto continent = [&] { return continent_index(continents, take<Hash>(in)); };
    roster.home_continent = version >= 4 ? continent() : -1;
    if (version >= 4) {
        roster.continents.clear();
        for (auto n = take<Hash>(in); n; --n) roster.continents.push_back(continent());
    }
    if (version >= 9) wire::Read(in, roster.peak);
    else {
        const bool ever_built = version >= 5 && take<bool>(in);
        roster.peak = roster.Size() ? roster.Size() : Hash(ever_built);
    }
    if (version >= 7 && version <= 9) take<bool>(in);
    roster.extra_off_continent = version >= 8 ? take<Id>(in) : 0;
    b.rules.population_after_conquest = version >= 13 ? take<Id>(in) : 0;
    if (version >= 11) {
        read_types(in, city.production.buildings, buildings.banned);
        read_types(in, city.production.districts, b.player.districts->banned_districts);
        if (version >= 12) read_types(in, city.production.districts, buildings.district_bans);
        read_types(in, city.production.projects, b.rules.banned_projects);
    }
    auto& pairs = overrides.replacements;
    if (version == 14) {
        std::vector<Id> legacy;
        read_types(in, city.production.buildings, legacy);
        for (Id replacement : legacy) {
            if (Hash(replacement) >= overrides.definitions.size()) continue;
            const auto bases = overrides.definitions[replacement].replaces;
            const auto first = std::ranges::find_if(bases, [](Id base) { return base != -1; });
            if (first != bases.end()) pairs.emplace_back(*first, replacement);
        }
    } else if (version >= 15) {
        pairs.clear();
        for (auto n = take<Hash>(in); n; --n) ReadPair(in, pairs.emplace_back());
    }
    auto traits = overrides.traits;
    traits.overrides = pairs;
    buildings.SetCanEverConstruct(overrides.definitions, traits);
    overrides.world.RefreshViews();
    return in;
}

} // namespace Simulation
