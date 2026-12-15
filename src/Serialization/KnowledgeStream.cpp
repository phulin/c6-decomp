#include "Serialization/KnowledgeStream.hpp"
#include "Serialization/Stream.hpp"

#include "GameCore/AI/ArmyKnowledge.hpp"
#include "GameCore/AI/BarbarianKnowledge.hpp"
#include "GameCore/AI/PlayerKnowledge.hpp"
#include "GameCore/AI/TradeKnowledge.hpp"
#include "GameCore/AI/WarKnowledge.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "Serialization/Array.hpp"

namespace Serialization {
namespace {
namespace ai = GameCore::AI;
using Simulation::MessageStream::Read;
using Simulation::MessageStream::Write;

void readVersion(IStream& in, unsigned expected) {
    unsigned version;
    Read(in.bytes, version);
    if (version != expected) throw std::invalid_argument("unsupported knowledge record version");
}

void writeSequence(OStream& out, const auto& rows, auto write) {
    Write(out.bytes, unsigned(rows.size()));
    for (const auto& row : rows) write(row);
}

void readSequence(IStream& in, auto& rows, auto read) {
    rows.clear();
    unsigned count;
    Read(in.bytes, count);
    if (count > INT32_MAX) throw std::invalid_argument("invalid knowledge sequence length");
    // Grow as records arrive so a short stream cannot force a large reservation.
    for (unsigned i = 0; i < count; ++i) {
        if (rows.size() == rows.capacity()) rows.reserve(i ? i * 2 : 1);
        read(rows.emplace_back());
    }
}
} // namespace

using Simulation::MessageStream::Read;
using Simulation::MessageStream::Write;

// Linux XP2 RVA 0x1ffcc40
OStream& operator<<(OStream& out, const ai::UnitInfo& unit) {
    Write(out.bytes, 2u);
    Write(out.bytes, unit.UnitId);
    Write(out.bytes, unit.KnownDamage);
    Write(out.bytes, unit.MilitaryFormation);
    Write(out.bytes, unit.Location);
    Write(out.bytes, unit.AreaId);
    Write(out.bytes, unit.RegionId);
    Write(out.bytes, unit.TurnsSinceObservation);
    return out;
}

// Linux XP2 RVA 0x1ffccc0
IStream& operator>>(IStream& in, ai::UnitInfo& unit) {
    readVersion(in, 2);
    Read(in.bytes, unit.UnitId);
    Read(in.bytes, unit.KnownDamage);
    Read(in.bytes, unit.MilitaryFormation);
    Read(in.bytes, unit.Location);
    Read(in.bytes, unit.AreaId);
    Read(in.bytes, unit.RegionId);
    Read(in.bytes, unit.TurnsSinceObservation);
    return in;
}

// Linux XP2 RVA 0x1ffceb0
OStream& operator<<(OStream& out, const ai::ArmyKnowledge& army) {
    Write(out.bytes, 4u);
    Write(out.bytes, army.size() != 0);
    if (army.size()) {
        const auto& units = GameCore::Definitions::GetUnitDefinitions();
        if (army.size() < units.GetCount()) throw std::logic_error("missing army unit buckets");
        WriteIndexHashArray(out.bytes, army.m_armySize.data(), units, [&](std::ostream&, const auto& rows) {
            writeSequence(out, rows, [&](const auto& unit) { out << unit; });
        });
    }
    return out;
}

// Linux XP2 RVA 0x1ffcf20
IStream& operator>>(IStream& in, ai::ArmyKnowledge& army) {
    readVersion(in, 4);
    bool present;
    Read(in.bytes, present);
    // XP2 skips the entire array on absence, preserving any prior observations.
    if (present) {
        const auto& units = GameCore::Definitions::GetUnitDefinitions();
        army.m_armySize.resize(units.GetCount());
        ReadIndexHashArray(in.bytes, army.m_armySize.data(), units, [&](std::istream&, auto& rows) {
            readSequence(in, rows, [&](auto& unit) { in >> unit; });
        });
    }
    return in;
}

// Linux XP2 RVA 0x1ffcfe0
OStream& operator<<(OStream& out, const ai::BarbarianKnowledge& camp) {
    Write(out.bytes, 1u);
    Write(out.bytes, camp.m_campLocation);
    Write(out.bytes, camp.m_turnsSinceObservation);
    WriteIndexToHash(out.bytes, unsigned(camp.m_guard), GameCore::Definitions::GetUnitDefinitions());
    return out;
}

// Linux XP2 RVA 0x1ffd040
IStream& operator>>(IStream& in, ai::BarbarianKnowledge& camp) {
    readVersion(in, 1);
    Read(in.bytes, camp.m_campLocation);
    Read(in.bytes, camp.m_turnsSinceObservation);
    camp.m_guard = GameCore::UnitTypes(ReadHashToIndex(in.bytes, GameCore::Definitions::GetUnitDefinitions()));
    return in;
}

// Linux XP2 RVA 0x1ffd090
OStream& operator<<(OStream& out, const ai::PlayerKnowledge& player) {
    Write(out.bytes, 1u);
    Write(out.bytes, player.m_playerId);
    Write(out.bytes, player.m_victoryProgress);
    return out;
}

// Linux XP2 RVA 0x1ffd0e0
IStream& operator>>(IStream& in, ai::PlayerKnowledge& player) {
    readVersion(in, 1);
    Read(in.bytes, player.m_playerId);
    Read(in.bytes, player.m_victoryProgress);
    return in;
}

// Linux XP2 RVA 0x1ffd120
OStream& operator<<(OStream& out, const ai::WarKnowledge& war) {
    Write(out.bytes, 1u);
    Write(out.bytes, war.m_opponent);
    Write(out.bytes, war.m_goalScore);
    Write(out.bytes, war.m_currentTally);
    Write(out.bytes, war.m_isActive);
    return out;
}

// Linux XP2 RVA 0x1ffd180
IStream& operator>>(IStream& in, ai::WarKnowledge& war) {
    readVersion(in, 1);
    Read(in.bytes, war.m_opponent);
    Read(in.bytes, war.m_goalScore);
    Read(in.bytes, war.m_currentTally);
    Read(in.bytes, war.m_isActive);
    return in;
}

// Linux XP2 RVA 0x1ffd1e0
OStream& operator<<(OStream& out, const ai::TradeKnowledge& trade) {
    Write(out.bytes, 1u);
    Write(out.bytes, trade.m_owner);
    const auto& best = trade.m_bestTradeCity;
    Write(out.bytes, best.m_kFromCity);
    Write(out.bytes, best.m_kToCity);
    auto writeValue = [&](const auto& value) { Write(out.bytes, value); };
    writeSequence(out, best.m_kTradeYieldValuesForOriginCity, writeValue);
    writeSequence(out, best.m_kTradeYieldValuesForDestinationCity, writeValue);
    Write(out.bytes, best.m_eBestYieldForDestinationCity);
    Write(out.bytes, best.m_eBestYieldForOriginCity);
    Write(out.bytes, best.m_xTotalValue);
    return out;
}

// Linux XP2 RVA 0x1ffd270
IStream& operator>>(IStream& in, ai::TradeKnowledge& trade) {
    readVersion(in, 1);
    Read(in.bytes, trade.m_owner);
    auto& best = trade.m_bestTradeCity;
    Read(in.bytes, best.m_kFromCity);
    Read(in.bytes, best.m_kToCity);
    auto readValue = [&](auto& value) { Read(in.bytes, value); };
    readSequence(in, best.m_kTradeYieldValuesForOriginCity, readValue);
    readSequence(in, best.m_kTradeYieldValuesForDestinationCity, readValue);
    Read(in.bytes, best.m_eBestYieldForDestinationCity);
    Read(in.bytes, best.m_eBestYieldForOriginCity);
    Read(in.bytes, best.m_xTotalValue);
    return in;
}

} // namespace Serialization
