#include "Serialization/GameStatsErasStream.hpp"

#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/CommemorationType.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Game/History/Stream.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/Stats.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Techs.hpp"
#include "Serialization/Hash.hpp"

#include <bit>
#include <stdexcept>

namespace GameCore::Game {
namespace {
using Simulation::MessageStream::Read;
using Simulation::MessageStream::Write;
using Hash = std::uint32_t;
constexpr int stats_version = 4, eras_version = 30;
constexpr Hash player_slots = 64;

void version(std::istream& in, int expected) {
    int value;
    Read(in, value);
    if (value != expected) throw std::runtime_error("unexpected Stats or Eras version");
}

bool has_definitions() {
    return Context::Globals::GetContext() && Context::Globals::GetDefinitions();
}

void write_counts(std::ostream& out, const std::vector<int>& values, auto definitions) {
    if (!has_definitions() && values.empty()) {
        Write(out, 0u);
        return;
    }
    if (!has_definitions()) throw std::logic_error("missing game statistics definitions");
    const auto& rows = definitions();
    if (values.size() != rows.GetCount()) throw std::logic_error("statistics and definitions differ in size");
    Write(out, rows.GetCount());
    for (Hash i = 0; i < rows.GetCount(); ++i) {
        Write(out, rows.At(i)->GetTypeHash());
        Write(out, values[i]);
    }
}

void read_counts(std::istream& in, std::vector<int>& values, auto definitions) {
    Hash count;
    Read(in, count);
    if (!count) return;
    if (!has_definitions()) throw std::logic_error("missing game statistics definitions");
    const auto& rows = definitions();
    for (; count; --count) {
        const int index = Serialization::ReadHashToIndex(in, rows);
        int value;
        Read(in, value);
        if (index >= 0) values.at(index) = value;
    }
}

void write_values(std::ostream& out, const auto& values) {
    if (values.size() > UINT32_MAX) throw std::length_error("too many era values");
    Write(out, Hash(values.size()));
    for (auto value : values) Write(out, value);
}

void read_values(std::istream& in, auto& values, Hash size = 0) {
    Hash count;
    Read(in, count);
    values.clear();
    for (Hash i = 0; i < count; ++i) {
        int value;
        Read(in, value);
        if (!size || i < size) values.push_back(value);
    }
    // Both fixed-width rows are resized with zero fill after deserialization.
    if (size) values.resize(size, 0);
}

void write_commemorations(std::ostream& out, const Eras::CommemorateOptions& values) {
    Write(out, Hash(values.size()));
    if (values.empty()) return;
    if (!has_definitions()) throw std::logic_error("missing commemoration definitions");
    const auto& rows = Definitions::GetCommemorationTypeDefinitions();
    for (auto value : values) Serialization::WriteIndexToHash(out, Hash(value), rows);
}

void read_commemorations(std::istream& in, Eras::CommemorateOptions& values) {
    Hash count;
    Read(in, count);
    values.clear();
    if (!count) return;
    if (!has_definitions()) throw std::logic_error("missing commemoration definitions");
    const auto& rows = Definitions::GetCommemorationTypeDefinitions();
    for (; count; --count)
        values.push_back(static_cast<CommemorationTypes>(Serialization::ReadHashToIndex(in, rows)));
}

// Linux XP2 RVA 0x2993ae0
std::ostream& operator<<(std::ostream& out, const Eras::PlayerChoices& row) {
    Write(out, eras_version);
    write_commemorations(out, row.vCommemorateOptions);
    write_values(out, row.vComplimentOptions);
    write_commemorations(out, row.vActiveCommemorations);
    return Write(out, row.iNumAllowedCommemorations);
}

// Linux XP2 RVA 0x2993b40
std::istream& operator>>(std::istream& in, Eras::PlayerChoices& row) {
    version(in, eras_version);
    read_commemorations(in, row.vCommemorateOptions);
    read_values(in, row.vComplimentOptions);
    read_commemorations(in, row.vActiveCommemorations);
    return Read(in, row.iNumAllowedCommemorations);
}

using Scores = Eras::PlayerScores;
// The conversion modifier precedes the boost fields on the wire.
constexpr int Scores::*modifiers[] = {
    &Scores::iEraScorePerCityReligionConversion,
    &Scores::iEraScorePerTechBoost,
    &Scores::iEraScorePerCivicBoost,
    &Scores::iEraScorePerCurrentTech,
    &Scores::iEraScorePerCurrentCivic,
    &Scores::iEraScorePerDistrictConstructed,
    &Scores::iEraScorePerNonBarbarianUnitKilled,
    &Scores::iEraScorePerCorpsKilled,
    &Scores::iEraScorePerArmyKilled,
    &Scores::iEraScorePerTradeRouteCompleted,
    &Scores::iEraScorePerContinentDiscovered,
    &Scores::iEraScorePerNaturalWonderDiscovered,
    &Scores::iEraScorePerNonBarbarianUnitSeaKilled,
    &Scores::iEraScorePerScienceBuildingConstructed,
    &Scores::iEraScorePerCultureBuildingConstructed,
    &Scores::iEraScorePerAerodromeBuildingConstructed,
    &Scores::iEraScorePerIndustrialBuildingConstructed,
    &Scores::iEraScorePerSpySuccessfulMission,
    &Scores::iEraScorePerArtifactExtracted,
    &Scores::iEraScorePerGreatPersonEarned,
    &Scores::iEraScorePerNonBarbarianUnitKilledByGDR,
    &Scores::iEraScorePerUnitPromotionEarned,
};

// Linux XP2 RVA 0x2993570
std::ostream& operator<<(std::ostream& out, const Scores& row) {
    Write(out, eras_version);
    write_values(out, row.vEraScores);
    for (auto field : modifiers) Write(out, row.*field);
    return out;
}

// Linux XP2 RVA 0x29936b0
std::istream& operator>>(std::istream& in, Scores& row) {
    version(in, eras_version);
    read_values(in, row.vEraScores, 22);
    for (auto field : modifiers) Read(in, row.*field);
    return in;
}

// Linux XP2 RVA 0x2993c70
std::ostream& operator<<(std::ostream& out, const Eras::PlayerThresholds& row) {
    Write(out, eras_version);
    Write(out, row.iGoldenAgeBaseThreshold);
    Write(out, row.iDarkAgeBaseThreshold);
    Write(out, row.iBaseline);
    write_values(out, row.vThresholdShifts);
    return out;
}

// Linux XP2 RVA 0x2993cd0
std::istream& operator>>(std::istream& in, Eras::PlayerThresholds& row) {
    version(in, eras_version);
    Read(in, row.iGoldenAgeBaseThreshold);
    Read(in, row.iDarkAgeBaseThreshold);
    Read(in, row.iBaseline);
    read_values(in, row.vThresholdShifts, 11);
    return in;
}

void write_players(std::ostream& out, const auto& rows) {
    if (rows.size() != player_slots) throw std::logic_error("uninitialized Eras player rows");
    Write(out, player_slots);
    for (const auto& row : rows) {
        if constexpr (Simulation::MessageStream::Scalar<typename std::decay_t<decltype(rows)>::value_type>)
            Write(out, row);
        else out << row;
    }
}

void read_players(std::istream& in, auto& rows, auto&&... args) {
    Hash count;
    Read(in, count);
    if (count != player_slots) throw std::runtime_error("invalid Eras player count");
    rows.clear();
    using T = typename std::decay_t<decltype(rows)>::value_type;
    for (Hash i = 0; i < count; ++i) {
        if constexpr (Simulation::MessageStream::Scalar<T>) {
            T value;
            Read(in, value);
            rows.push_back(value);
        } else {
            rows.emplace_back(args...);
            in >> rows.back();
        }
    }
}
} // namespace

// Linux XP2 RVA 0x2a1b4b0
std::ostream& operator<<(std::ostream& out, const Stats& stats) {
    Write(out, stats_version);
    write_counts(out, stats.constructed, Definitions::GetUnitDefinitions);
    write_counts(out, stats.buildings.counts, Definitions::GetBuildingDefinitions);
    Write(out, stats.alliances);
    Write(out, stats.emergency_alliances);
    Write(out, stats.free_cities);
    Write(out, stats.smallest);
    Write(out, stats.largest);
    Write(out, std::bit_cast<Hash>(stats.average));
    return Write(out, stats.killed);
}

// Linux XP2 RVA 0x2a1b570
std::istream& operator>>(std::istream& in, Stats& stats) {
    version(in, stats_version);
    stats.Reset();
    read_counts(in, stats.constructed, Definitions::GetUnitDefinitions);
    read_counts(in, stats.buildings.counts, Definitions::GetBuildingDefinitions);
    Read(in, stats.alliances);
    Read(in, stats.emergency_alliances);
    Read(in, stats.free_cities);
    Read(in, stats.smallest);
    Read(in, stats.largest);
    Hash bits;
    Read(in, bits);
    stats.average = std::bit_cast<float>(bits);
    return Read(in, stats.killed);
}

// Linux XP2 RVA 0x2993d70
std::ostream& operator<<(std::ostream& out, const Eras& eras) {
    Write(out, eras_version);
    Simulation::History::EraArchive{eras.game}.WriteEra(out, int(eras.GetCurrentEra()));
    Write(out, eras.start_turn);
    Write(out, eras.countdown);
    Write(out, eras.player_eras_changed);
    Write(out, eras.thresholds_calculated);
    write_players(out, eras.golden);
    write_players(out, eras.dark);
    write_players(out, eras.choices);
    write_players(out, eras.scores.current);
    write_players(out, eras.scores.previous);
    write_players(out, eras.older_scores);
    write_players(out, eras.thresholds);
    write_players(out, eras.credits);
    write_players(out, eras.always_allowed);
    write_players(out, eras.scores.extra_per_pride_moment);
    write_players(out, eras.scores.minimum_for_extra);
    write_players(out, eras.previous_thresholds);
    return out;
}

// Linux XP2 RVA 0x2993ea0
std::istream& operator>>(std::istream& in, Eras& eras) {
    version(in, eras_version);
    // Restore all views without firing the era transition signals.
    Simulation::History::EraArchive{eras.game}.ReadEra(in, eras.people.current_era);
    if (eras.technologies) eras.technologies->current_era = int(eras.GetCurrentEra());
    if (eras.civics) eras.civics->current_era = int(eras.GetCurrentEra());
    Read(in, eras.start_turn);
    Read(in, eras.countdown);
    Read(in, eras.player_eras_changed);
    Read(in, eras.thresholds_calculated);
    read_players(in, eras.golden);
    read_players(in, eras.dark);
    read_players(in, eras.choices);
    read_players(in, eras.scores.current);
    read_players(in, eras.scores.previous);
    read_players(in, eras.older_scores);
    read_players(in, eras.thresholds, eras.rules);
    read_players(in, eras.credits);
    read_players(in, eras.always_allowed);
    read_players(in, eras.scores.extra_per_pride_moment);
    read_players(in, eras.scores.minimum_for_extra);
    read_players(in, eras.previous_thresholds, eras.rules);
    return in;
}

} // namespace GameCore::Game
