#include "GameCore/Player/Processor.hpp"

#include "GameCore/Game/Initialization.hpp"
#include "Serialization/MessageStream.hpp"

#include <stdexcept>

namespace c6 {

// Linux XP2 RVA 0x2b5a6f0
void Processor::WritePlayerProcessor(std::ostream& out) const {
    using message_stream::Write;
    Write(out, std::int32_t{2});
    for (const auto& p : players) Write(out, p.needs_activation_event);
    for (const auto& p : players) Write(out, p.first_activation);
    for (const auto& p : players) Write(out, p.needs_activation);
    for (const auto& p : players) Write(out, p.automation_processed);
    for (const auto& p : players) Write(out, p.turn_complete);
    for (const auto& p : players) Write(out, p.game_turn_complete);
    for (const auto& p : players) Write(out, p.phase_updates);
    for (const auto& p : players) Write(out, p.turn_updates);
    for (const auto& p : players) Write(out, p.ai_updates);
    Write(out, active_count);
    Write(out, human_first_activated);
}

// Linux XP2 RVA 0x2b5a620
void Processor::ReadPlayerProcessor(std::istream& in) {
    using message_stream::Read;
    std::int32_t version;
    Read(in, version);
    for (auto& p : players) Read(in, p.needs_activation_event);
    for (auto& p : players) Read(in, p.first_activation);
    for (auto& p : players) Read(in, p.needs_activation);
    for (auto& p : players) Read(in, p.automation_processed);
    for (auto& p : players) Read(in, p.turn_complete);
    if (version >= 2) {
        for (auto& p : players) Read(in, p.game_turn_complete);
    }
    for (auto& p : players) Read(in, p.phase_updates);
    for (auto& p : players) Read(in, p.turn_updates);
    for (auto& p : players) Read(in, p.ai_updates);
    Read(in, active_count);
    Read(in, human_first_activated);
}

namespace world {

// Linux XP2 RVA 0x2a55eb0
Id TurnSegments::HashToIndex(std::uint32_t hash) const {
    const auto it = indices.find(hash);
    return it == indices.end() ? -1 : it->second;
}

// Linux XP2 RVA 0x2d51af0
std::uint32_t TurnSegments::IndexToHash(std::uint32_t index) const {
    if (index < indices.size()) {
        for (const auto& [hash, position] : indices) {
            if (position == static_cast<Id>(index)) return hash;
        }
        throw std::invalid_argument("missing turn segment index");
    }
    return indices.contains(index) ? index : UINT32_MAX;
}

// Linux XP2 RVA 0x2d51470
void TurnSegments::WriteIndexToHash(std::ostream& out, std::uint32_t index) const {
    message_stream::Write(out, IndexToHash(index));
}

// Linux XP2 RVA 0x2d4f9d0
std::ostream& TurnSegments::WriteSegment(std::ostream& out, std::uint32_t index) const {
    WriteIndexToHash(out, index);
    return out;
}

// Linux XP2 RVA 0x2d4fa00
std::istream& TurnSegments::ReadSegment(std::istream& in, std::uint32_t& index) const {
    std::uint32_t hash;
    message_stream::Read(in, hash);
    index = HashToIndex(hash);
    return in;
}

// Linux XP2 RVA 0x2a55ee0
bool TurnSegments::WriteIndexHashArray(std::ostream& out) const {
    using message_stream::Write;
    const auto count = static_cast<std::uint32_t>(indices.size());
    Write(out, count);
    for (std::uint32_t i = 0; i < count; ++i) {
        Write(out, IndexToHash(i));
        Write(out, disabled.at(i));
    }
    return true;
}

// Linux XP2 RVA 0x2a55ae0
std::ostream& TurnSegments::Write(std::ostream& out) const {
    WriteIndexHashArray(out);
    return out;
}

// Linux XP2 RVA 0x2a55dc0
bool TurnSegments::ReadIndexHashArray(std::istream& in) {
    using message_stream::Read;
    std::uint32_t count;
    Read(in, count);
    for (std::uint32_t i = 0; i < count; ++i) {
        std::uint32_t hash;
        Read(in, hash);
        const auto index = HashToIndex(hash);
        bool value;
        Read(in, value);
        if (index >= 0) disabled.at(index) = value;
    }
    return true;
}

// Linux XP2 RVA 0x2a55a90
std::istream& TurnSegments::Read(std::istream& in) {
    disabled.assign(indices.size(), false);
    ReadIndexHashArray(in);
    return in;
}

} // namespace world

namespace {

// The native list is shared. Here the world may own a subset of its live flags.
void CopySegmentFlags(const world::TurnSegments& source, world::TurnSegments& destination) {
    for (const auto& [hash, index] : destination.indices) {
        const auto from = source.HashToIndex(hash);
        if (from >= 0) destination.disabled.at(index) = source.disabled.at(from);
    }
}

} // namespace

// Linux XP2 RVA 0x2a547c0
void Processor::WritePhaseProcessor(std::ostream& out, const WorldTurnManager* world) const {
    using message_stream::Write;
    Write(out, std::int32_t{3});
    Write(out, phase);
    Write(out, static_cast<std::uint32_t>(phase_time_limit));
    if (world) {
        auto flags = segments;
        CopySegmentFlags(world->congress.segments, flags);
        flags.Write(out);
    } else {
        segments.Write(out);
    }
    segments.WriteSegment(out, last_valid_phase);
}

// Linux XP2 RVA 0x2a54690
void Processor::ReadPhaseProcessor(std::istream& in, const initialization::Configuration& config,
                                   WorldTurnManager* world) {
    using message_stream::Read;
    std::int32_t version;
    Read(in, version);
    Read(in, phase);
    Read(in, phase_time_limit);
    if (version >= 2) {
        segments.Read(in);
        if (world) CopySegmentFlags(segments, world->congress.segments);
        if (version >= 3) segments.ReadSegment(in, last_valid_phase);
    }
    if (config.phase_definitions)
        InitializeTurnPhaseData(*config.phase_definitions, config.GetTurnPhaseType());
}

// Linux XP2 RVA 0x2a0b1c0
void Processor::Write(std::ostream& out, const WorldTurnManager* world) const {
    using message_stream::Write;
    Write(out, std::int32_t{2});
    for (auto value : last_initial_ai) Write(out, value);
    for (auto id : turn_order) Write(out, id);
    Write(out, last_ai_turn);
    Write(out, turn_complete);
    Write(out, advance_turn);
    Write(out, new_game);
    WritePlayerProcessor(out);
    WritePhaseProcessor(out, world);
}

// Linux XP2 RVA 0x2a0b120
void Processor::Read(std::istream& in, const initialization::Configuration& config,
                     WorldTurnManager* world) {
    using message_stream::Read;
    std::int32_t version;
    Read(in, version);
    for (auto& value : last_initial_ai) Read(in, value);
    for (auto& id : turn_order) Read(in, id);
    Read(in, last_ai_turn);
    Read(in, turn_complete);
    Read(in, advance_turn);
    if (version >= 2) Read(in, new_game);
    else new_game = false;
    ReadPlayerProcessor(in);
    ReadPhaseProcessor(in, config, world);
}

// Linux XP2 RVA 0x28e4910
initialization::Hash initialization::Configuration::GetLastTurnPhaseType() const noexcept {
    return last_turn_phase_type.value_or(none);
}

// Linux XP2 RVA 0x28e4940
void initialization::Configuration::SetLastTurnPhaseType(Hash type) noexcept {
    last_turn_phase_type = type;
}

// Linux XP2 RVA 0x2a0b390
void Processor::InitializePostLoad(initialization::Configuration& config, TurnEffects& effects) {
    const auto type = config.GetTurnPhaseType();
    if (type == config.GetLastTurnPhaseType()) return;

    std::int32_t first = -1;
    for (auto id : LivingPlayers()) {
        const auto& p = players.at(id);
        if (p.human && p.IsTurnActive() && !p.IsSimultaneousTurns(GetPhaseTurnMode()) &&
            (first == -1 || id < first)) first = id;
    }
    if (first != -1) {
        for (auto id : LivingPlayers()) {
            auto& p = players.at(id);
            if (!p.human || p.IsSimultaneousTurns(GetPhaseTurnMode())) continue;
            if (p.IsTurnActive() && id != first) {
                SetTurnActive(id, false, effects);
                p.SetNeedsTurnActivate(true);
            }
            if (config.IsPlayByCloud() && id > first && !p.NeedsTurnActivate())
                p.SetNeedsTurnActivate(true);
        }
    }
    if (!advance_turn && !turn_complete && !new_game) {
        for (auto id : LivingPlayers()) {
            const auto& p = players.at(id);
            if (p.human && p.NeedsSimultaneousActivate(p.IsSimultaneousTurns(GetPhaseTurnMode())))
                SetTurnActive(id, true, effects);
        }
    }
    config.SetLastTurnPhaseType(type);
    effects.ReportLastTurnPhaseType(0x2e6f8494, config);
}

} // namespace c6
