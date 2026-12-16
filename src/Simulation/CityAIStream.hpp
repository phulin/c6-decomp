#pragma once

#include "GameCore/Context/Globals.hpp"
#include <deque>
#include "Serialization/Array.hpp"
#include "Serialization/TradeGraphStream.hpp"

namespace Serialization {

OStream& operator<<(OStream&, const GameCore::AI::UnitEfficiencyInfo&);
IStream& operator>>(IStream&, GameCore::AI::UnitEfficiencyInfo&);

namespace CityAI {
using Simulation::MessageStream::Read;
using Simulation::MessageStream::Write;
using Serialization::Read;
using Serialization::Write;

void put(std::ostream& out, const auto&... fields) {
    (Write(out, fields), ...);
}

void get(std::istream& in, auto&... fields) {
    (Read(in, fields), ...);
}

inline void requireDefinitions() {
    if (!GameCore::Context::Globals::GetContext() || !GameCore::Context::Globals::GetDefinitions())
        throw std::logic_error("missing city AI definitions");
}

inline void version(std::istream& in, unsigned expected) {
    unsigned value;
    get(in, value);
    if (value != expected) throw std::runtime_error("unsupported city AI stream version");
}

// Copying a Control::Handle subscribes to a live contract, discarding
// unresolved IDs. Stage decoded handles without relocating them on growth.
void readContracts(IStream& stream, auto& rows, auto& game) {
    unsigned count;
    get(stream.bytes, count);
    rows.clear();
    std::deque<std::remove_reference_t<decltype(rows[0])>> pending;
    for (unsigned i = 0; i < count; ++i) stream >> pending.emplace_back(game);
    rows.reserve(pending.size());
    for (auto& handle : pending) rows.emplace_back(std::move(handle));
}

void writeValues(std::ostream& out, const auto& rows) {
    put(out, unsigned(rows.size()));
    for (const auto& value : rows) put(out, value);
}

void readValues(std::istream& in, auto& rows) {
    unsigned count;
    get(in, count);
    rows.clear();
    for (unsigned i = 0; i < count; ++i) get(in, rows.emplace_back());
}

void writeIndexed(std::ostream& out, const auto& rows, const auto& definitions, unsigned row = 0) {
    const auto width = unsigned(definitions.GetCount());
    if (width && row >= rows.size() / width) throw std::logic_error("missing city AI evaluation row");
    Serialization::WriteIndexHashArray(out, width ? rows.data() + width * row : nullptr, definitions);
}

void readIndexed(std::istream& in, auto& rows, const auto& definitions, unsigned row = 0) {
    const auto width = unsigned(definitions.GetCount());
    if (width && row >= rows.size() / width) throw std::runtime_error("invalid city AI evaluation row");
    Serialization::ReadIndexHashArray(in, width ? rows.data() + width * row : nullptr, definitions);
}

void writeRows(OStream& stream, const auto& rows) {
    put(stream.bytes, unsigned(rows.size()));
    for (const auto& row : rows) stream << row;
}

void readRows(IStream& stream, auto& rows) {
    unsigned count;
    get(stream.bytes, count);
    rows.clear();
    for (unsigned i = 0; i < count; ++i) stream >> rows.emplace_back();
}

} // namespace CityAI
} // namespace Serialization
