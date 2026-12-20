#include "Serialization/Stream.hpp"
#include "Serialization/GameEconomyResearchStream.hpp"
#include "GameCore/Unit/Operations/MakeTradeRoute.hpp"
#include "Simulation/Economic.hpp"
#include "Serialization/PlayerID.hpp"
#include "Serialization/EconomicStream.hpp"

#include "Serialization/MessageStream.hpp"
#include "Serialization/MapResources.hpp"
#include "Serialization/StringStream.hpp"

#include <array>
#include <algorithm>
#include <stdexcept>

namespace Simulation::MessageStream {

// Linux XP2 RVA 0x264bed0
std::ostream& WriteString(std::ostream& out, const std::string& value) {
    if (value.size() > UINT32_MAX) throw std::length_error("string exceeds XP2 size field");
    Write(out, static_cast<std::uint32_t>(value.size()));
    if (!out.write(value.data(), value.size())) throw std::runtime_error("string write failed");
    return out;
}

// Linux XP2 RVA 0x264d200
std::istream& ReadString(std::istream& in, std::string& value) {
    std::uint32_t length;
    Read(in, length);
    if (!length) return in;
    std::array<char, 2048> buffer;
    std::string text;
    while (length) {
        const auto n = std::min<std::size_t>(length, buffer.size());
        if (!in.read(buffer.data(), n)) throw std::runtime_error("short string body");
        text.append(buffer.data(), n);
        length -= n;
    }
    value = std::move(text);
    return in;
}

} // namespace Simulation::MessageStream

namespace Simulation::Monopolies {
namespace {
using MessageStream::Read;
using MessageStream::Write;
constexpr Int version = 2;

std::ostream& write_rows(std::ostream& out, const auto& rows, auto emit) {
    Write(out, static_cast<Hash>(rows.size()));
    for (const auto& row : rows) emit(row);
    return out;
}

std::istream& read_rows(std::istream& in, auto& rows, auto decode) {
    rows.clear();
    Hash count;
    Read(in, count);
    for (Hash i = 0; i < count; ++i) decode(rows.emplace_back());
    return in;
}
} // namespace

// Linux XP2 RVA 0x2646140
std::ostream& Archive::WriteSummary(std::ostream& out, const GameCore::Game::Economic::ResourceMonopolySummary& row) const {
    Write(out, version);
    Initialization::WritePlayerID(out, row.player);
    return Write(out, row.count);
}

// Linux XP2 RVA 0x2646180
std::istream& Archive::ReadSummary(std::istream& in, GameCore::Game::Economic::ResourceMonopolySummary& row) const {
    Int stored;
    Read(in, stored);
    Initialization::ReadPlayerID(in, row.player);
    return Read(in, row.count);
}

// Linux XP2 RVA 0x26461c0
std::ostream& Archive::WriteIndustry(std::ostream& out, const GameCore::Game::Economic::PlayerIndustry& row) const {
    Write(out, version);
    Initialization::WritePlayerID(out, row.player);
    WriteResource(out, resources, row.resource);
    return Write(out, row.deactivated);
}

// Linux XP2 RVA 0x2646210
std::istream& Archive::ReadIndustry(std::istream& in, GameCore::Game::Economic::PlayerIndustry& row) const {
    Int stored;
    Read(in, stored);
    Initialization::ReadPlayerID(in, row.player);
    row.resource = ReadResource(in, resources);
    if (stored >= 2) Read(in, row.deactivated);
    else row.deactivated = false;
    return in;
}

// Linux XP2 RVA 0x2646280
std::ostream& Archive::WriteCorporation(std::ostream& out, const GameCore::Game::Economic::PlayerCorporation& row) const {
    Write(out, version);
    Initialization::WritePlayerID(out, row.player);
    WriteResource(out, resources, row.resource);
    Write(out, row.deactivated);
    Write(out, row.location);
    return MessageStream::WriteString(out, row.name);
}

// Linux XP2 RVA 0x26462e0
std::istream& Archive::ReadCorporation(std::istream& in, GameCore::Game::Economic::PlayerCorporation& row) const {
    Int stored;
    Read(in, stored);
    Initialization::ReadPlayerID(in, row.player);
    row.resource = ReadResource(in, resources);
    if (stored >= 2) {
        Read(in, row.deactivated);
        Read(in, row.location);
        MessageStream::ReadString(in, row.name);
    } else {
        row.deactivated = false;
        row.location = PlotCoord::Default();
        row.name.clear();
    }
    return in;
}

// Linux XP2 RVA 0x264e610
std::ostream& Archive::WriteCounts(std::ostream& out, const Counts& rows) const {
    return write_rows(out, rows, [&](const auto& row) {
        write_rows(out, row, [&](Int count) { Write(out, count); });
    });
}

// Linux XP2 RVA 0x264e060
std::istream& Archive::ReadCounts(std::istream& in, Counts& rows) const {
    return read_rows(in, rows, [&](auto& row) {
        read_rows(in, row, [&](Int& count) { Read(in, count); });
    });
}

// Linux XP2 RVA 0x264f840
std::ostream& Archive::WriteSummaries(std::ostream& out, const std::vector<GameCore::Game::Economic::ResourceMonopolySummary>& rows) const {
    return write_rows(out, rows, [&](const auto& row) { WriteSummary(out, row); });
}

// Linux XP2 RVA 0x264f570
std::istream& Archive::ReadSummaries(std::istream& in, std::vector<GameCore::Game::Economic::ResourceMonopolySummary>& rows) const {
    return read_rows(in, rows, [&](auto& row) { ReadSummary(in, row); });
}

// Linux XP2 RVA 0x2650c10
std::ostream& Archive::WriteIndustries(std::ostream& out, const std::vector<GameCore::Game::Economic::PlayerIndustry>& rows) const {
    return write_rows(out, rows, [&](const auto& row) { WriteIndustry(out, row); });
}

// Linux XP2 RVA 0x2650680
std::istream& Archive::ReadIndustries(std::istream& in, std::vector<GameCore::Game::Economic::PlayerIndustry>& rows) const {
    return read_rows(in, rows, [&](auto& row) { ReadIndustry(in, row); });
}

// Linux XP2 RVA 0x2652110
std::ostream& Archive::WriteCorporations(std::ostream& out, const std::vector<GameCore::Game::Economic::PlayerCorporation>& rows) const {
    return write_rows(out, rows, [&](const auto& row) { WriteCorporation(out, row); });
}

// Linux XP2 RVA 0x2651af0
std::istream& Archive::ReadCorporations(std::istream& in, std::vector<GameCore::Game::Economic::PlayerCorporation>& rows) const {
    return read_rows(in, rows, [&](auto& row) { ReadCorporation(in, row); });
}

std::ostream& Archive::WriteManager(std::ostream& out, const GameCore::Game::Economic::Manager& manager) const {
    Write(out, version);
    WriteCounts(out, manager.controlled_);
    WriteSummaries(out, manager.summaries_);
    WriteIndustries(out, manager.industries);
    return WriteCorporations(out, manager.corporations);
}

std::istream& Archive::ReadManager(std::istream& in, GameCore::Game::Economic::Manager& manager) const {
    Int stored;
    Read(in, stored);
    ReadCounts(in, manager.controlled_);
    ReadSummaries(in, manager.summaries_);
    ReadIndustries(in, manager.industries);
    return ReadCorporations(in, manager.corporations);
}

} // namespace Simulation::Monopolies

namespace Serialization {

// Linux XP2 RVA 0x26463a0
OStream& operator<<(OStream& out, const GameCore::Game::Economic::Manager& manager) {
    const Simulation::TradeOperations::Resources resources{out.definitions};
    Simulation::Monopolies::Archive{resources}.WriteManager(out.bytes, manager);
    return out;
}

// Linux XP2 RVA 0x2646400
IStream& operator>>(IStream& in, GameCore::Game::Economic::Manager& manager) {
    const Simulation::TradeOperations::Resources resources{in.definitions};
    Simulation::Monopolies::Archive{resources}.ReadManager(in.bytes, manager);
    return in;
}

} // namespace Serialization

namespace Serialization {

// Linux XP2 RVA 0x2d51b90
OStream& operator<<(OStream& out, const std::string& text) {
    out << static_cast<unsigned int>(text.size());
    for (char c : text) out << c;
    return out;
}

// Linux XP2 RVA 0x2d51c40
IStream& operator>>(IStream& in, std::string& text) {
    unsigned int size = 0;
    in >> size;
    if (size > in.GetSizeLeft()) throw std::runtime_error("short string body");
    text.resize(size, 'z');
    for (char& c : text) in >> c;
    return in;
}

} // namespace Serialization
