#include "Serialization/PlayerTradeStream.hpp"
#include "Serialization/PlayerID.hpp"
#include "GameCore/Player/Instance.hpp"

#include "Serialization/ArrayStream.hpp"
#include "Serialization/VersionedYieldStream.hpp"

namespace Simulation::Initialization {
namespace {
using MessageStream::Read;
using MessageStream::Write;
using MessageStream::YieldArrayStream;
using Trade::Amounts;
using Rates = Trade::PlayerRates;
using Table = PlayerTradeStream::Table;
using Definitions = PlayerTradeStream::Definitions;

Id definition_index(Definitions rows, Hash key) {
    if (key < rows.size()) return Id(key);
    const auto found = std::ranges::find(rows, key);
    return found == rows.end() ? -1 : Id(found - rows.begin());
}

// Transpose the simulator's sparse, yield-major tables at the wire boundary.
Amounts collect(const PlayerTradeStream& stream, Table table, Id key) {
    Amounts row(stream.yields.size());
    for (const auto& [yield, rates] : stream.state.rates) {
        if (Hash(yield) >= row.size()) continue;
        const auto& values = rates.*table;
        if (auto it = values.find(key); it != values.end()) row[yield] = it->second;
    }
    return row;
}

void replace(const PlayerTradeStream& stream, Table table, Id key, const Amounts& row) {
    if (row.size() != stream.yields.size()) throw std::invalid_argument("trade yield row size mismatch");
    for (std::size_t i = 0; i < row.size(); ++i) {
        if (row[i]) (stream.state.rates[i].*table)[key] = row[i];
        else if (auto it = stream.state.rates.find(i); it != stream.state.rates.end())
            (it->second.*table).erase(key);
    }
}

bool write_table(const PlayerTradeStream& stream, std::ostream& out, Table table, Definitions rows) {
    Write(out, Hash(rows.size()));
    for (std::size_t i = 0; i < rows.size(); ++i) {
        Write(out, rows[i]);
        stream.WriteList(out, collect(stream, table, Id(i)));
    }
    return true;
}

bool read_table(const PlayerTradeStream& stream, std::istream& in, Table table,
                Id (PlayerTradeStream::*index)(Hash) const) {
    Hash count, key;
    Read(in, count);
    Amounts row;
    for (Hash i = 0; i < count; ++i) {
        Read(in, key);
        const auto id = (stream.*index)(key);
        stream.ReadList(in, row);
        if (id >= 0) replace(stream, table, id, row);
    }
    return true;
}
} // namespace

// Linux XP2 RVA 0x1ffbe70
Id PlayerTradeStream::ImprovementIndex(Hash key) const {
    return definition_index(improvements, key);
}

// Linux XP2 RVA 0x21951d0
Id PlayerTradeStream::TerrainIndex(Hash key) const {
    return definition_index(terrains, key);
}

// Linux XP2 RVA 0x1ff7480
std::ostream& PlayerTradeStream::WriteList(std::ostream& out, const Amounts& row) const {
    YieldArrayStream{yields}.WriteYields(out, row);
    return out;
}

// Linux XP2 RVA 0x1ff7100
std::istream& PlayerTradeStream::ReadList(std::istream& in, Amounts& row) const {
    row.assign(yields.size(), 0);
    YieldArrayStream{yields}.ReadYields(in, row);
    return in;
}

// Linux XP2 RVA 0x2b98240
std::istream& PlayerTradeStream::ReadVersionedList(std::istream& in, Amounts& row, Id version,
                                                  Id first, Amounts fallback) const {
    if (version >= first) return ReadList(in, row);
    row = std::move(fallback);
    return in;
}

// Linux XP2 RVA 0x2b97fb0
bool PlayerTradeStream::WriteImprovements(std::ostream& out, Table table) const {
    return write_table(*this, out, table, improvements);
}

// Linux XP2 RVA 0x2b98040
bool PlayerTradeStream::WriteTerrains(std::ostream& out, Table table) const {
    return write_table(*this, out, table, terrains);
}

// Linux XP2 RVA 0x2b98ba0
bool PlayerTradeStream::ReadImprovements(std::istream& in, Table table) const {
    return read_table(*this, in, table, &PlayerTradeStream::ImprovementIndex);
}

// Linux XP2 RVA 0x2b98c60
bool PlayerTradeStream::ReadTerrains(std::istream& in, Table table) const {
    return read_table(*this, in, table, &PlayerTradeStream::TerrainIndex);
}

// Linux XP2 RVA 0x2b982b0
bool PlayerTradeStream::ReadVersionedImprovements(std::istream& in, Table table, Id version,
                                                 Id first, const Amounts& fallback) const {
    if (version >= first) return ReadImprovements(in, table);
    for (std::size_t i = 0; i < improvements.size(); ++i) replace(*this, table, Id(i), fallback);
    return true;
}

// Linux XP2 RVA 0x2b98340
bool PlayerTradeStream::ReadVersionedTerrains(std::istream& in, Table table, Id version,
                                             Id first, const Amounts& fallback) const {
    if (version >= first) return ReadTerrains(in, table);
    for (std::size_t i = 0; i < terrains.size(); ++i) replace(*this, table, Id(i), fallback);
    return true;
}

// The two first-post histories use one byte per player. Live trade state
// requires all 64 slots, so reject any other length after consuming the vector.
// Linux XP2 RVA 0x2b980f0
std::istream& PlayerTradeStream::ReadHistory(std::istream& in, History& history, Id version,
                                            Id first, const History& fallback) {
    if (version < first) history = fallback;
    else if (MessageStream::ReadArray(in, history) != history.size())
        throw std::invalid_argument("unexpected trading post history length");
    return in;
}

namespace {
struct Counter { Id GameCore::Player::Trade::*field; Id first; };
constexpr Counter counters[]{
    {&GameCore::Player::Trade::extra_range, 2}, {&GameCore::Player::Trade::improved_level, 10},
    {&GameCore::Player::Trade::immediate_post, 14}, {&GameCore::Player::Trade::gain_radius, 15},
    {&GameCore::Player::Trade::anyone_plunder_favor, 21}, {&GameCore::Player::Trade::anyone_trade_to_favor, 22},
    {&GameCore::Player::Trade::extra_land, 2}, {&GameCore::Player::Trade::extra_water, 2},
    {&GameCore::Player::Trade::free_tech, 24}, {&GameCore::Player::Trade::free_civic, 29},
    {&GameCore::Player::Trade::meeting_capacity, 28}, {&GameCore::Player::Trade::forbid_domestic_land, 26},
    {&GameCore::Player::Trade::forbid_international_land, 26}
};
struct Rate { Id Rates::*field; Id first = 0; Id whole = 0; };
constexpr Rate bonuses[]{
    {&Rates::flat}, {&Rates::domestic}, {&Rates::city_state, 30}, {&Rates::international},
    {&Rates::domestic_overseas, 5}, {&Rates::international_overseas, 5}, {&Rates::cultural, 34},
    {&Rates::city_state_district, 6}, {&Rates::ally_origin, 8}, {&Rates::ally_destination, 8},
    {&Rates::suzerain_origin, 33}, {&Rates::suzerain_destination, 33}, {&Rates::give_foreign}
};
constexpr Rate modifiers[]{
    {&Rates::domestic_specialty, 4}, {&Rates::foreign_post, 7}, {&Rates::own_post, 7},
    {&Rates::path_tile, 25}, {&Rates::per_follower, 32}, {&Rates::international_multiplier, 27, 1},
    {&Rates::origin_multiplier, 18, 1}, {&Rates::destination_multiplier, 18, 1}
};
constexpr Rate international_specialty{&Rates::international_specialty, 13};
constexpr Table improvement_tables[]{&Rates::origin_improvement, &Rates::destination_improvement};
constexpr Table terrain_tables[]{&Rates::origin_domestic_terrain, &Rates::destination_domestic_terrain,
                                 &Rates::origin_international_terrain, &Rates::destination_international_terrain};

Trade::DefinitionCounts counts(const PlayerTradeStream& stream) {
    if (stream.yields.size() > INT32_MAX || stream.improvements.size() > INT32_MAX ||
        stream.terrains.size() > INT32_MAX) throw std::length_error("trade catalog too large");
    return {Id(stream.yields.size()), Id(stream.improvements.size()), Id(stream.terrains.size())};
}
} // namespace

// Linux XP2 RVA 0x2b92910
std::ostream& PlayerTradeStream::WriteTrade(std::ostream& out) const {
    const auto sizes = counts(*this);
    if (state.definitions.yields != sizes.yields || state.definitions.improvements != sizes.improvements ||
        state.definitions.terrains != sizes.terrains)
        throw std::invalid_argument("trade definition counts differ from catalog");
    Write(out, Id{35});
    WritePlayerID(out, state.owner == -1 ? -1 : state.GetPlayer());
    Write(out, state.capacity);
    Write(out, state.last_capacity);
    for (auto counter : counters) Write(out, state.*counter.field);
    MessageStream::WriteArray(out, state.granted_civic);
    MessageStream::WriteArray(out, state.granted_tech);

    const auto write_rate = [&](Rate rate) {
        Amounts values(yields.size(), Rates{}.*rate.field);
        for (const auto& [yield, row] : state.rates)
            if (Hash(yield) < values.size()) values[yield] = row.*rate.field;
        YieldArrayStream{yields}.WriteYields(out, values);
    };
    for (auto rate : bonuses) write_rate(rate);
    Write(out, state.progress_divisor);
    for (auto rate : modifiers) write_rate(rate);
    for (Id id = 0; id < 64; ++id) WriteList(out, collect(*this, &Rates::per_player, id));
    for (auto table : improvement_tables) WriteImprovements(out, table);
    WriteImprovements(out, &Rates::local_improvement);
    write_rate(international_specialty);
    for (auto table : terrain_tables) WriteTerrains(out, table);
    Write(out, state.majors_disabled);
    Write(out, state.minors_disabled);
    return Write(out, state.domestic_disabled);
}

// Linux XP2 RVA 0x2b92f00
std::istream& PlayerTradeStream::ReadTrade(std::istream& in) const {
    Id version, owner;
    Read(in, version);
    ReadPlayerID(in, owner);
    if (owner != player.id || owner < 0) throw std::invalid_argument("trade owner mismatch");
    state.Initialize(owner, player.IsParticipant(), counts(*this));
    Read(in, state.capacity);
    if (version >= 9) Read(in, state.last_capacity);
    else state.last_capacity = state.capacity;
    for (auto counter : counters)
        if (version >= counter.first) Read(in, state.*counter.field);
    ReadHistory(in, state.granted_civic, version, 35, state.granted_civic);
    ReadHistory(in, state.granted_tech, version, 35, state.granted_tech);

    const auto read_rate = [&](Rate rate) {
        const Id initial = Rates{}.*rate.field;
        Amounts values(yields.size(), initial);
        if (rate.first) MessageStream::ReadVersionedYields(in, yields, values, version, rate.first, rate.whole);
        else YieldArrayStream{yields}.ReadYields(in, values);
        for (std::size_t i = 0; i < values.size(); ++i)
            if (values[i] != initial) state.rates[i].*rate.field = values[i];
    };
    for (auto rate : bonuses) read_rate(rate);
    if (version >= 3) Read(in, state.progress_divisor);
    for (auto rate : modifiers) read_rate(rate);

    if (version == 11) {
        Hash count;
        Read(in, count);
        for (Hash i = 0; i < count; ++i) {
            std::int16_t obsolete;
            Read(in, obsolete);
        }
    }
    const Amounts zero(yields.size());
    Amounts row;
    const auto read_rows = [&](Table table, Id size, Id first) {
        for (Id id = 0; id < size; ++id) {
            ReadVersionedList(in, row, version, first, zero);
            replace(*this, table, id, row);
        }
    };
    read_rows(&Rates::per_player, 64, 12);
    // The v16 positional rows are consumed, then overwritten by the v17
    // keyed readers' zero defaults even when no keyed data follows.
    if (version < 17)
        for (auto table : improvement_tables) read_rows(table, state.definitions.improvements, 16);
    for (auto table : improvement_tables) ReadVersionedImprovements(in, table, version, 17, zero);
    ReadVersionedImprovements(in, &Rates::local_improvement, version, 31, zero);
    read_rate(international_specialty);
    ReadVersionedTerrains(in, &Rates::origin_domestic_terrain, version, 20, zero);
    ReadVersionedTerrains(in, &Rates::destination_domestic_terrain, version, 20, zero);
    ReadVersionedTerrains(in, &Rates::origin_international_terrain, version, 19, zero);
    ReadVersionedTerrains(in, &Rates::destination_international_terrain, version, 19, zero);
    if (version >= 23) {
        Read(in, state.majors_disabled);
        Read(in, state.minors_disabled);
        Read(in, state.domestic_disabled);
    }
    return in;
}

} // namespace Simulation::Initialization
