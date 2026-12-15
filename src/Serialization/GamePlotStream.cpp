#include "Serialization/GamePlotStream.hpp"

#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Archaeology.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "GameCore/Unit/RockBand.hpp"
#include "Serialization/Hash.hpp"
#include "Serialization/PlayerID.hpp"
#include "Serialization/StringStream.hpp"

#include <stdexcept>
#include <utility>

namespace Serialization {
namespace {
namespace game = GameCore::Game;
namespace fallout = GameCore::Game::Fallout;
using Simulation::Initialization::ReadPlayerID;
using Simulation::Initialization::WritePlayerID;
using Simulation::MessageStream::Read;
using Simulation::MessageStream::Write;
constexpr int parks_version = 1, archaeology_version = 2, fallout_version = 4;

void version(IStream& in, int expected) {
    int saved;
    Read(in.bytes, saved);
    if (saved != expected) throw std::runtime_error("unsupported game plot record version");
}

const auto& eras() {
    using Globals = GameCore::Context::Globals;
    if (!Globals::GetContext() || !Globals::GetDefinitions())
        throw std::logic_error("missing archaeology era definitions");
    return GameCore::Definitions::GetEraDefinitions();
}

void write_rows(OStream& out, const auto& rows) {
    if (rows.size() > INT32_MAX) throw std::length_error("too many game plot records");
    Write(out.bytes, std::uint32_t(rows.size()));
    for (const auto& row : rows) out << row;
}

template<class Rows>
Rows read_rows(IStream& in) {
    std::uint32_t count;
    Read(in.bytes, count);
    if (count > INT32_MAX) throw std::runtime_error("invalid game plot record count");
    // Do not preallocate based on an unchecked count or expose a partial row.
    Rows rows;
    for (; count; --count) in >> rows.emplace_back();
    return rows;
}

GameCore::PlayerTypes read_player(IStream& in) {
    int id;
    ReadPlayerID(in.bytes, id);
    return GameCore::PlayerTypes(id);
}
} // namespace

// Linux XP2 RVA 0x2a048f0
OStream& operator<<(OStream& out, const game::ParkData& row) {
    Write(out.bytes, parks_version);
    WritePlayerID(out.bytes, int(row.founder));
    Write(out.bytes, row.turn);
    Write(out.bytes, std::uint32_t(row.plots.size()));
    for (int plot : row.plots) Write(out.bytes, plot);
    Simulation::MessageStream::WriteString(out.bytes, {row.name.c_str(), row.name.GetLength()});
    return out;
}

// Linux XP2 RVA 0x2a04950
IStream& operator>>(IStream& in, game::ParkData& row) {
    version(in, parks_version);
    row.founder = read_player(in);
    Read(in.bytes, row.turn);
    std::uint32_t count;
    Read(in.bytes, count);
    if (count > INT32_MAX) throw std::runtime_error("invalid park plot count");
    row.plots.clear();
    for (; count; --count) {
        int plot;
        Read(in.bytes, plot);
        row.plots.push_back(plot);
    }
    std::string name;
    Simulation::MessageStream::ReadString(in.bytes, name);
    row.name.Assign(name.data(), name.size());
    return in;
}

// Linux XP2 RVA 0x2a049b0
OStream& operator<<(OStream& out, const game::NationalParks& manager) {
    Write(out.bytes, parks_version);
    write_rows(out, manager.parks);
    return out;
}

// Linux XP2 RVA 0x2a049f0
IStream& operator>>(IStream& in, game::NationalParks& manager) {
    version(in, parks_version);
    auto parks = read_rows<decltype(manager.parks)>(in);
    auto& tiles = manager.world.tiles;
    for (const auto& park : parks) {
        if (park.plots.empty()) throw std::runtime_error("park without a base plot");
        for (int index : park.plots)
            if (std::uint32_t(index) >= tiles.size()) throw std::runtime_error("invalid park plot");
    }
    // Tile flags mirror the owned list. Neither removal nor designation events fire on load.
    manager.Reset();
    manager.parks = std::move(parks);
    for (const auto& park : manager.parks)
        for (int index : park.plots) tiles[index].national_park = true;
    return in;
}

// Linux XP2 RVA 0x295ea00
OStream& operator<<(OStream& out, const game::ArchaeologicalRecord& row) {
    Write(out.bytes, archaeology_version);
    Write(out.bytes, row.type);
    Write(out.bytes, row.location);
    WritePlayerID(out.bytes, row.first_player);
    WriteIndexToHash(out.bytes, row.first_era, eras());
    WritePlayerID(out.bytes, row.second_player);
    WriteIndexToHash(out.bytes, row.second_era, eras());
    return out;
}

// Linux XP2 RVA 0x295ea70
IStream& operator>>(IStream& in, game::ArchaeologicalRecord& row) {
    version(in, archaeology_version);
    Read(in.bytes, row.type);
    Read(in.bytes, row.location);
    ReadPlayerID(in.bytes, row.first_player);
    row.first_era = ReadHashToIndex(in.bytes, eras());
    ReadPlayerID(in.bytes, row.second_player);
    row.second_era = ReadHashToIndex(in.bytes, eras());
    return in;
}

// Linux XP2 RVA 0x295eae0
OStream& operator<<(OStream& out, const game::Archaeology& manager) {
    Write(out.bytes, archaeology_version);
    write_rows(out, manager.records);
    Write(out.bytes, manager.land_generated);
    Write(out.bytes, manager.sea_generated);
    return out;
}

// Linux XP2 RVA 0x295eb40
IStream& operator>>(IStream& in, game::Archaeology& manager) {
    version(in, archaeology_version);
    auto records = read_rows<decltype(manager.records)>(in);
    bool land, sea;
    Read(in.bytes, land);
    Read(in.bytes, sea);
    manager.records = std::move(records);
    manager.land_generated = land;
    manager.sea_generated = sea;
    return in;
}

// Linux XP2 RVA 0x29a7ff0
OStream& operator<<(OStream& out, const fallout::Instance& row) {
    Write(out.bytes, fallout_version);
    Write(out.bytes, row.turns);
    Write(out.bytes, row.prevents_work);
    return out;
}

// Linux XP2 RVA 0x29a8030
IStream& operator>>(IStream& in, fallout::Instance& row) {
    version(in, fallout_version);
    Read(in.bytes, row.turns);
    Read(in.bytes, row.prevents_work);
    return in;
}

// Linux XP2 RVA 0x29a8070
OStream& operator<<(OStream& out, const fallout::NuclearReactors& row) {
    Write(out.bytes, fallout_version);
    Write(out.bytes, row.plot);
    WritePlayerID(out.bytes, int(row.owner));
    Write(out.bytes, row.age);
    Write(out.bytes, row.last_accident);
    return out;
}

// Linux XP2 RVA 0x29a80d0
IStream& operator>>(IStream& in, fallout::NuclearReactors& row) {
    version(in, fallout_version);
    Read(in.bytes, row.plot);
    row.owner = read_player(in);
    Read(in.bytes, row.age);
    Read(in.bytes, row.last_accident);
    return in;
}

// Linux XP2 RVA 0x29a8130
OStream& operator<<(OStream& out, const fallout::Manager& manager) {
    Write(out.bytes, fallout_version);
    write_rows(out, manager.plots);
    write_rows(out, manager.reactors);
    Write(out.bytes, manager.damage_override);
    return out;
}

// Linux XP2 RVA 0x29a8190
IStream& operator>>(IStream& in, fallout::Manager& manager) {
    version(in, fallout_version);
    auto plots = read_rows<decltype(manager.plots)>(in);
    auto reactors = read_rows<decltype(manager.reactors)>(in);
    int damage;
    Read(in.bytes, damage);
    manager.plots = std::move(plots);
    manager.reactors = std::move(reactors);
    manager.damage_override = damage;
    return in;
}

} // namespace Serialization
