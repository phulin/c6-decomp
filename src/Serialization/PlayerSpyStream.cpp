#include "Serialization/PlayerSpyStream.hpp"
#include "Serialization/PlayerID.hpp"

#include "GameCore/Player/Elimination.hpp"
#include "Serialization/MessageStream.hpp"
#include "Serialization/PlayerFaithStream.hpp"
#include "GameCore/Unit/Commands/Handlers.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"

namespace Simulation::Initialization {
namespace {
using GameCore::PlayerTypes;
using GameCore::UnitPromotionTypes;
using MessageStream::Read;
using MessageStream::Write;
using In = std::istream;
using Out = std::ostream;
constexpr Id current_version = 17;

template<class T = Id>
T take(In& in) {
    T value;
    Read(in, value);
    return value;
}

template<class Rows, class Encode>
void write_rows(Out& out, const Rows& rows, Encode encode) {
    if (rows.size() > UINT32_MAX) throw std::length_error("espionage sequence too large");
    Write(out, Hash(rows.size()));
    for (const auto& row : rows) encode(row);
}

template<class T, class Decode>
void read_rows(In& in, std::vector<T>& rows, Decode decode) {
    rows.clear();
    for (auto left = take<Hash>(in); left; --left) decode(rows.emplace_back());
}

PlayerTypes read_player(In& in) {
    Id id;
    ReadPlayerID(in, id);
    return PlayerTypes(id);
}
} // namespace

// Linux XP2 RVA 0x20e9b70
Hash PlayerSpyStream::OperationHash(Hash value) const {
    if (value < operations.size()) return operations.At(value)->GetTypeHash();
    return operations.Find(value) ? value : UINT32_MAX;
}

// Linux XP2 RVA 0x20e9f70
Id PlayerSpyStream::OperationIndex(Hash value) const {
    const auto* row = operations.Find(value);
    return row ? Id(row->GetCollectionIndex()) : -1;
}

// Linux XP2 RVA 0x20e8250
void PlayerSpyStream::WriteOperation(Out& out, Hash value) const {
    Write(out, OperationHash(value));
}

// Linux XP2 RVA 0x20e8570
Id PlayerSpyStream::ReadVersionedOperation(In& in, Id version, Id since, Id fallback) const {
    return version < since ? fallback : OperationIndex(take<Hash>(in));
}

// Linux XP2 RVA 0x2af3fc0
void PlayerSpyStream::WriteResult(Out& out, Id result) {
    Write(out, result);
}

// Linux XP2 RVA 0x2af3fe0
void PlayerSpyStream::ReadResult(In& in, Id& result) {
    Read(in, result);
}

// Linux XP2 RVA 0x2af3f10
Out& PlayerSpyStream::WritePromotions(Out& out, const Promotions& rows) const {
    write_rows(out, rows, [&](UnitPromotionTypes id) { commands.WritePromotion(out, Id(id)); });
    return out;
}

// Linux XP2 RVA 0x2af5670
In& PlayerSpyStream::ReadPromotions(In& in, Promotions& rows) const {
    rows.clear();
    const auto count = take<Hash>(in);
    if (count) rows.reserve(count);
    for (Hash i = 0; i < count; ++i) {
        auto& id = rows.emplace_back();
        id = UnitPromotionTypes(commands.ReadPromotion(in));
    }
    return in;
}

// Linux XP2 RVA 0x2af3f70
In& PlayerSpyStream::ReadVersionedPromotion(In& in, UnitPromotionTypes& id, Id version, Id since,
                                             UnitPromotionTypes fallback) const {
    id = version >= since ? UnitPromotionTypes(commands.ReadPromotion(in)) : fallback;
    return in;
}

// Linux XP2 RVA 0x2af3f90
In& PlayerSpyStream::ReadVersionedPromotions(In& in, Promotions& rows, Id version, Id since,
                                             const Promotions& fallback) const {
    if (version >= since) return ReadPromotions(in, rows);
    rows = fallback;
    return in;
}

// Linux XP2 RVA 0x2aefe20
Out& PlayerSpyStream::WriteCaptured(Out& out, const GameCore::Player::CapturedSpy& spy) const {
    Write(out, current_version);
    WritePlayerID(out, Id(spy.m_eOwningPlayer));
    Write(out, spy.m_eUnitTypeHash);
    Write(out, spy.m_iNameIndex);
    Write(out, spy.m_iLevel);
    commands.WritePromotion(out, Id(spy.m_ePromotion));
    return WritePromotions(out, spy.m_ePromotions);
}

// Linux XP2 RVA 0x2aefe90
In& PlayerSpyStream::ReadCaptured(In& in, GameCore::Player::CapturedSpy& spy) const {
    const auto version = take(in);
    spy.m_eOwningPlayer = read_player(in);
    spy.m_eUnitTypeHash = version >= 7 ? take<Hash>(in) : 0;
    Read(in, spy.m_iNameIndex);
    spy.m_iLevel = version >= 7 ? take(in) : 1;
    ReadVersionedPromotion(in, spy.m_ePromotion, version, 7, UnitPromotionTypes(-1));
    ReadVersionedPromotions(in, spy.m_ePromotions, version, 8, spy.m_ePromotions);
    return in;
}

// Linux XP2 RVA 0x2aeff70
Out& PlayerSpyStream::WriteOffMap(Out& out, const GameCore::Player::OffMapSpy& spy) const {
    Write(out, current_version);
    Write(out, spy.m_eUnitTypeHash);
    Write(out, spy.m_iNameIndex);
    Write(out, spy.m_iLevel);
    Write(out, spy.m_iExperiencePoints);
    Write(out, spy.m_iReturnTurn);
    Write(out, spy.m_kReturnLocation);
    WritePlayerID(out, Id(spy.m_eReturnCityOwner));
    Write(out, spy.m_aiController);
    WritePromotions(out, spy.m_ePromotions);
    return Write(out, spy.m_iOldUnitID);
}

// Linux XP2 RVA 0x2af0010
In& PlayerSpyStream::ReadOffMap(In& in, GameCore::Player::OffMapSpy& spy) const {
    const auto version = take(in);
    Read(in, spy.m_eUnitTypeHash);
    Read(in, spy.m_iNameIndex);
    Read(in, spy.m_iLevel);
    spy.m_iExperiencePoints = version >= 12 ? take(in) : 0;
    if (version <= 12) (void)commands.ReadPromotion(in);
    Read(in, spy.m_iReturnTurn);
    Read(in, spy.m_kReturnLocation);
    if (version >= 13) spy.m_eReturnCityOwner = read_player(in);
    else spy.m_eReturnCityOwner = PlayerTypes(-1);
    spy.m_aiController = version >= 5 ? take<Hash>(in) : UINT32_MAX;
    ReadVersionedPromotions(in, spy.m_ePromotions, version, 8, spy.m_ePromotions);
    spy.m_iOldUnitID = version >= 14 ? take<Hash>(in) : UINT32_MAX;
    return in;
}

// Linux XP2 RVA 0x2af0150
Out& PlayerSpyStream::WriteSource(Out& out, const GameCore::Player::CityWithSources& row) {
    Write(out, current_version);
    WritePlayerID(out, Id(row.m_ePlayer));
    Write(out, row.m_uiID);
    return Write(out, row.m_iExpireTurn);
}

// Linux XP2 RVA 0x2af01a0
In& PlayerSpyStream::ReadSource(In& in, GameCore::Player::CityWithSources& row) {
    (void)take(in);
    row.m_ePlayer = read_player(in);
    Read(in, row.m_uiID);
    return Read(in, row.m_iExpireTurn);
}

// Linux XP2 RVA 0x2af01f0
Out& PlayerSpyStream::WriteMission(Out& out, const GameCore::Player::MissionHistoryRecord& row) const {
    Write(out, current_version);
    Write(out, row.name);
    WriteOperation(out, row.operation);
    Write(out, row.city);
    WritePlayerID(out, row.target);
    Write(out, row.plot);
    Write(out, row.turn);
    WriteResult(out, row.result);
    WriteResult(out, row.escape_result);
    Write(out, row.level);
    return Write(out, row.extra);
}

// Linux XP2 RVA 0x2af02a0
In& PlayerSpyStream::ReadMission(In& in, GameCore::Player::MissionHistoryRecord& row) const {
    const auto version = take(in);
    Read(in, row.name);
    row.operation = ReadVersionedOperation(in, version, 9, -1);
    Read(in, row.city);
    ReadPlayerID(in, row.target);
    row.plot = version >= 15 ? take(in) : -1;
    Read(in, row.turn);
    ReadResult(in, row.result);
    ReadResult(in, row.escape_result);
    Read(in, row.level);
    row.extra = version >= 11 ? take(in) : -1;
    return in;
}

// Linux XP2 RVA 0x2af03a0
Out& PlayerSpyStream::WriteCounterYield(Out& out, const GameCore::Player::Espionage::CounterYield& row) {
    Write(out, current_version);
    WriteYieldType(out, row.yield);
    Write(out, row.amount);
    return Write(out, row.divisor);
}

// Linux XP2 RVA 0x2af03f0
In& PlayerSpyStream::ReadCounterYield(In& in, GameCore::Player::Espionage::CounterYield& row) {
    (void)take(in);
    ReadYieldType(in, row.yield);
    Read(in, row.amount);
    return Read(in, row.divisor);
}

// Linux XP2 RVA 0x2af0440
Out& PlayerSpyStream::WriteTargetYield(Out& out, const GameCore::Player::TargetCitySpyYieldPercent& row) {
    Write(out, current_version);
    WriteYieldType(out, int(row.m_eYieldType));
    return Write(out, row.m_iPercent);
}

// Linux XP2 RVA 0x2af0480
In& PlayerSpyStream::ReadTargetYield(In& in, GameCore::Player::TargetCitySpyYieldPercent& row) {
    (void)take(in);
    Id yield;
    ReadYieldType(in, yield);
    row.m_eYieldType = GameCore::YieldTypes{yield};
    return Read(in, row.m_iPercent);
}

// Linux XP2 RVA 0x2af04c0
Out& PlayerSpyStream::WriteEspionage(Out& out) const {
    Write(out, current_version);
    Write(out, state.capacity);
    write_rows(out, captivity.spies, [&](const auto& row) { WriteCaptured(out, row); });
    write_rows(out, state.off_map, [&](const auto& row) { WriteOffMap(out, row); });
    write_rows(out, state.sources, [&](const auto& row) { WriteSource(out, row); });
    Write(out, state.global_offense);
    Write(out, state.global_defense);
    Write(out, state.extra_boosts);
    write_rows(out, state.history, [&](const auto& row) { WriteMission(out, row); });
    write_rows(out, state.counter_yields, [&](const auto& row) { WriteCounterYield(out, row); });
    write_rows(out, state.target_yields, [&](const auto& row) { WriteTargetYield(out, row); });
    return out;
}

// Linux XP2 RVA 0x2af0580
In& PlayerSpyStream::ReadEspionage(In& in) const {
    const auto version = take(in);
    Read(in, state.capacity);
    read_rows(in, captivity.spies, [&](auto& row) { ReadCaptured(in, row); });
    // Missing vectors use themselves as the fallback. Only present lists clear.
    if (version >= 3) read_rows(in, state.off_map, [&](auto& row) { ReadOffMap(in, row); });
    if (version >= 4) read_rows(in, state.sources, [&](auto& row) { ReadSource(in, row); });
    state.global_offense = version >= 2 ? take(in) : 0;
    state.global_defense = version >= 2 ? take(in) : 0;
    state.extra_boosts = version >= 6 ? take(in) : 0;
    if (version >= 10) read_rows(in, state.history, [&](auto& row) { ReadMission(in, row); });
    if (version >= 16) read_rows(in, state.counter_yields, [&](auto& row) { ReadCounterYield(in, row); });
    if (version >= 17) read_rows(in, state.target_yields, [&](auto& row) { ReadTargetYield(in, row); });
    return in;
}

} // namespace Simulation::Initialization
