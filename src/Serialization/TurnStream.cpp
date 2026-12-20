#include "GameCore/Reporting/ConfigurationEvent/Functions.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "GameCore/Player/Processor.hpp"
#include "Simulation/TurnEffects.hpp"

#include "GameCore/Game/Initialization.hpp"
#include "Serialization/MessageStream.hpp"

#include <stdexcept>

namespace GameCore::Phase {

// Linux XP2 RVA 0x2b5a6f0
void Processor::WritePlayerProcessor(std::ostream& out) const {
    using Simulation::MessageStream::Write;
    Simulation::MessageStream::Write(out, std::int32_t{2});
    for (const auto& p : players) Simulation::MessageStream::Write(out, p.needs_activation_event);
    for (const auto& p : players) Simulation::MessageStream::Write(out, p.first_activation);
    for (const auto& p : players) Simulation::MessageStream::Write(out, p.needs_activation);
    for (const auto& p : players) Simulation::MessageStream::Write(out, p.automation_processed);
    for (const auto& p : players) Simulation::MessageStream::Write(out, p.turn_complete);
    for (const auto& p : players) Simulation::MessageStream::Write(out, p.game_turn_complete);
    for (const auto& p : players) Simulation::MessageStream::Write(out, p.phase_updates);
    for (const auto& p : players) Simulation::MessageStream::Write(out, p.turn_updates);
    for (const auto& p : players) Simulation::MessageStream::Write(out, p.ai_updates);
    Simulation::MessageStream::Write(out, active_count);
    Simulation::MessageStream::Write(out, human_first_activated);
}

// Linux XP2 RVA 0x2b5a620
void Processor::ReadPlayerProcessor(std::istream& in) {
    using Simulation::MessageStream::Read;
    std::int32_t version;
    Simulation::MessageStream::Read(in, version);
    for (auto& p : players) Simulation::MessageStream::Read(in, p.needs_activation_event);
    for (auto& p : players) Simulation::MessageStream::Read(in, p.first_activation);
    for (auto& p : players) Simulation::MessageStream::Read(in, p.needs_activation);
    for (auto& p : players) Simulation::MessageStream::Read(in, p.automation_processed);
    for (auto& p : players) Simulation::MessageStream::Read(in, p.turn_complete);
    if (version >= 2) {
        for (auto& p : players) Simulation::MessageStream::Read(in, p.game_turn_complete);
    }
    for (auto& p : players) Simulation::MessageStream::Read(in, p.phase_updates);
    for (auto& p : players) Simulation::MessageStream::Read(in, p.turn_updates);
    for (auto& p : players) Simulation::MessageStream::Read(in, p.ai_updates);
    Simulation::MessageStream::Read(in, active_count);
    Simulation::MessageStream::Read(in, human_first_activated);
}

} // namespace GameCore::Phase

namespace Simulation {

namespace World {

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
    MessageStream::Write(out, IndexToHash(index));
}

// Linux XP2 RVA 0x2d4f9d0
std::ostream& TurnSegments::WriteSegment(std::ostream& out, std::uint32_t index) const {
    WriteIndexToHash(out, index);
    return out;
}

// Linux XP2 RVA 0x2d4fa00
std::istream& TurnSegments::ReadSegment(std::istream& in, std::uint32_t& index) const {
    std::uint32_t hash;
    MessageStream::Read(in, hash);
    index = HashToIndex(hash);
    return in;
}

// Linux XP2 RVA 0x2a55ee0
bool TurnSegments::WriteIndexHashArray(std::ostream& out) const {
    using MessageStream::Write;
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
    using MessageStream::Read;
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

} // namespace World

namespace {

// The native list is shared. Here the world may own a subset of its live flags.
void CopySegmentFlags(const World::TurnSegments& source, World::TurnSegments& destination) {
    for (const auto& [hash, index] : destination.indices) {
        const auto from = source.HashToIndex(hash);
        if (from >= 0) destination.disabled.at(index) = source.disabled.at(from);
    }
}

} // namespace

}

namespace GameCore::Phase {

// Linux XP2 RVA 0x2a547c0
void Processor::WritePhaseProcessor(std::ostream& out, const Simulation::WorldTurnManager* world) const {
    using Simulation::MessageStream::Write;
    Simulation::MessageStream::Write(out, std::int32_t{3});
    Simulation::MessageStream::Write(out, phase);
    Simulation::MessageStream::Write(out, static_cast<std::uint32_t>(phase_time_limit));
    if (world) {
        auto flags = segments;
        Simulation::CopySegmentFlags(world->congress.segments, flags);
        flags.Write(out);
    } else {
        segments.Write(out);
    }
    segments.WriteSegment(out, last_valid_phase);
}

// Linux XP2 RVA 0x2a54690
void Processor::ReadPhaseProcessor(std::istream& in, const GameCore::Configuration::Game::Instance& config,
                                   Simulation::WorldTurnManager* world) {
    using Simulation::MessageStream::Read;
    std::int32_t version;
    Simulation::MessageStream::Read(in, version);
    Simulation::MessageStream::Read(in, phase);
    Simulation::MessageStream::Read(in, phase_time_limit);
    if (version >= 2) {
        segments.Read(in);
        if (world) Simulation::CopySegmentFlags(segments, world->congress.segments);
        if (version >= 3) segments.ReadSegment(in, last_valid_phase);
    }
    if (config.phase_definitions)
        InitializeTurnPhaseData(*config.phase_definitions, config.GetTurnPhaseType());
}

// Linux XP2 RVA 0x2a0b1c0
void Processor::Write(std::ostream& out, const Simulation::WorldTurnManager* world) const {
    using Simulation::MessageStream::Write;
    Simulation::MessageStream::Write(out, std::int32_t{2});
    for (auto value : last_initial_ai) Simulation::MessageStream::Write(out, value);
    for (auto id : turn_order) Simulation::MessageStream::Write(out, id);
    Simulation::MessageStream::Write(out, last_ai_turn);
    Simulation::MessageStream::Write(out, turn_complete);
    Simulation::MessageStream::Write(out, advance_turn);
    Simulation::MessageStream::Write(out, new_game);
    WritePlayerProcessor(out);
    WritePhaseProcessor(out, world);
}

// Linux XP2 RVA 0x2a0b120
void Processor::Read(std::istream& in, const GameCore::Configuration::Game::Instance& config,
                     Simulation::WorldTurnManager* world) {
    using Simulation::MessageStream::Read;
    std::int32_t version;
    Simulation::MessageStream::Read(in, version);
    for (auto& value : last_initial_ai) Simulation::MessageStream::Read(in, value);
    for (auto& id : turn_order) Simulation::MessageStream::Read(in, id);
    Simulation::MessageStream::Read(in, last_ai_turn);
    Simulation::MessageStream::Read(in, turn_complete);
    Simulation::MessageStream::Read(in, advance_turn);
    if (version >= 2) Simulation::MessageStream::Read(in, new_game);
    else new_game = false;
    ReadPlayerProcessor(in);
    ReadPhaseProcessor(in, config, world);
}

} // namespace GameCore::Phase

namespace GameCore::Configuration::Game {

// Linux XP2 RVA 0x28e4910
Simulation::Initialization::Hash Instance::GetLastTurnPhaseType() const noexcept {
    return last_turn_phase_type.value_or(Simulation::Initialization::none);
}

// Linux XP2 RVA 0x28e4940
void Instance::SetLastTurnPhaseType(Simulation::Initialization::Hash type) noexcept {
    last_turn_phase_type = type;
}

} // namespace GameCore::Configuration::Game

namespace GameCore::Phase {

// Linux XP2 RVA 0x2a0b390
void Processor::InitializePostLoad(GameCore::Configuration::Game::Instance& config, Simulation::TurnEffects& effects) {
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
    Reporting::ConfigurationEvent::Send({0x2e6f8494, Utilities::MakeHash("LAST_TURN_PHASE_TYPE")},
                                        config.EditRootValues().values);
    effects.ReportLastTurnPhaseType(0x2e6f8494, config);
}

} // namespace GameCore::Phase
