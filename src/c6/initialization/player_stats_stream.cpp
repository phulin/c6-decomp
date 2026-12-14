#include "c6/initialization/player_stats_stream.hpp"

#include "c6/message_stream/array_stream.hpp"
#include "c6/score/score.hpp"
#include "c6/initialization/starting_grants.hpp"

#include <algorithm>
#include <stdexcept>

namespace c6::initialization {
namespace {
using message_stream::Read;
using message_stream::Write;

template<class T>
T take(std::istream& in) {
    T value;
    Read(in, value);
    return value;
}

void require_size(std::size_t expected, std::size_t actual) {
    if (expected != actual || expected > UINT32_MAX)
        throw std::invalid_argument("statistics definition count mismatch");
}

void check_state(const PlayerStatsStream& codec) {
    const auto& s = codec.state;
    if (!s.player || !s.score || s.score->id != s.congress.id ||
        (s.player->statistics && s.player->statistics != &s) ||
        (s.congress.statistics && s.congress.statistics != &s))
        throw std::invalid_argument("statistics require matching player and score bindings");
    require_size(codec.units.rows.size(), s.definitions.size());
    require_size(codec.projects.rows.size(), s.project_count);
    require_size(codec.yield_array.yields.size(), s.yield_count);
}

bool write_pairs(std::ostream& out, std::span<const Hash> keys, std::span<const Id> values) {
    require_size(keys.size(), values.size());
    Write(out, Hash(keys.size()));
    for (std::size_t i = 0; i < keys.size(); ++i) {
        Write(out, keys[i]);
        Write(out, values[i]);
    }
    return true;
}

bool read_pairs(std::istream& in, std::size_t count, std::span<Id> values, auto index) {
    require_size(count, values.size());
    for (auto n = take<Hash>(in); n; --n) {
        const Id i = index(take<Hash>(in));
        const Id value = take<Id>(in);
        if (i >= 0) values[i] = value;
    }
    return true;
}

PlayerStatsStream::Tracked child(stats::DiplomaticStep& step) {
    auto& p = step.points;
    return {p.total_q8, p.minimum_q8, p.maximum_q8, step.include_steps, step.steps};
}
} // namespace

PlayerStatsStream::Tracked PlayerStatsStream::VictoryPoints() const {
    auto& h = state.history;
    return {state.congress.victory_points_q8, h.diplomatic_minimum_q8, h.diplomatic_maximum_q8,
            h.include_diplomatic_steps, h.diplomatic_steps};
}

// Linux XP2 RVA 0x2d50a60
void PlayerStatsStream::SaveTracked(std::ostream& out, Tracked value, unsigned depth) const {
    if (depth > 64 || value.steps.size() > INT32_MAX)
        throw std::length_error("excessive statistics history");
    Write(out, Hash{1});
    Write(out, value.total_q8);
    Write(out, value.include_steps);
    for (const auto bound : {value.minimum_q8, value.maximum_q8}) {
        Write(out, bound.has_value());
        if (bound) Write(out, *bound);
    }
    Write(out, Id(value.steps.size()));
    for (auto& step : value.steps) {
        Write(out, step.priority);
        Write(out, step.source);
        if (!write_label) throw std::logic_error("missing statistics step label writer");
        write_label(out, step);
        SaveTracked(out, child(step), depth + 1);
    }
}

// Linux XP2 RVA 0x2d50c00
void PlayerStatsStream::LoadTracked(std::istream& in, Tracked value, unsigned depth) const {
    if (depth > 64) throw std::length_error("excessive statistics history");
    const Id version = take<Id>(in);
    value.total_q8 = version >= 1 ? take<Id>(in) : 0;
    value.include_steps = version < 1 || take<bool>(in);
    // A missing bound leaves the previous setting intact. Existing steps
    // survive this call too. The enclosing Stats reader does its own reset.
    if (version >= 1 && take<bool>(in)) value.minimum_q8 = take<Id>(in);
    if (version >= 1 && take<bool>(in)) value.maximum_q8 = take<Id>(in);
    const Id count = version >= 1 ? take<Id>(in) : 0;
    if (count < 0) throw std::invalid_argument("negative statistics step count");
    for (Id i = 0; i < count; ++i) {
        Step step{};
        Read(in, step.priority);
        Read(in, step.source);
        if (!read_label) throw std::logic_error("missing statistics step label reader");
        read_label(in, step);
        LoadTracked(in, child(step), depth + 1);
        value.steps.push_back(std::move(step));
    }
}

// Linux XP2 RVA 0x2009620
bool PlayerStatsStream::WriteUnits(std::ostream& out) const {
    return write_pairs(out, units.rows, state.constructed);
}

// Linux XP2 RVA 0x2008df0
bool PlayerStatsStream::ReadUnits(std::istream& in) const {
    return read_pairs(in, units.rows.size(), state.constructed, [&](Hash key) { return units.HashToIndex(key); });
}

// Linux XP2 RVA 0x2b4a870
bool PlayerStatsStream::WriteProjects(std::ostream& out) const {
    return write_pairs(out, projects.rows, state.projects.counts);
}

// Linux XP2 RVA 0x2b4a770
bool PlayerStatsStream::ReadProjects(std::istream& in) const {
    return read_pairs(in, projects.rows.size(), state.projects.counts,
                      [&](Hash key) { return projects.HashToIndex(key); });
}

// Linux XP2 RVA 0x2b84dc0
bool PlayerStatsStream::ReadVersionedProjects(std::istream& in, Id version, Id since, Id fallback) const {
    if (version >= since) return ReadProjects(in);
    require_size(projects.rows.size(), state.projects.counts.size());
    std::ranges::fill(state.projects.counts, fallback);
    return true;
}

// Linux XP2 RVA 0x2004ba0
bool PlayerStatsStream::ReadVersionedYields(std::istream& in, Id version, Id since, Id fallback_q8) const {
    if (version >= since) return yield_array.ReadYields(in, state.yields_q8);
    require_size(yield_array.yields.size(), state.yields_q8.size());
    std::ranges::fill(state.yields_q8, fallback_q8);
    return true;
}

// Linux XP2 RVA 0x2b7c710
std::ostream& PlayerStatsStream::WriteStats(std::ostream& out) const {
    check_state(*this);
    const auto& h = state.history;
    Write(out, Id{27});
    for (Id value : {state.player->max_melee, state.player->max_ranged, h.max_bombard, h.military,
                     h.gold_strength, h.strength[1], h.strength[2], h.strength[0], h.barbarians,
                     h.camps, state.score->tiles_pillaged, h.city_hits, h.revolted, h.annexed,
                     h.lost_disloyalty, h.gained_disloyalty, h.alliances, h.emergency_alliances,
                     h.levy_gold, h.emergencies, h.governors, h.assignments})
        Write(out, value);
    SaveTracked(out, VictoryPoints());
    Write(out, h.previous_favor);
    Write(out, h.current_favor);
    Write(out, h.favor_gains);
    Write(out, h.science_q8);
    Write(out, h.science_per_turn_q8);
    WriteUnits(out);
    WriteProjects(out);
    if (state.lost_plots.size() > UINT32_MAX) throw std::length_error("too many lost wonder plots");
    Write(out, Hash(state.lost_plots.size()));
    for (Id plot : state.lost_plots) Write(out, plot);
    yield_array.WriteYields(out, state.yields_q8);

    const auto& o = h.observations;
    for (auto slots : {&o.removed, &o.parks, &o.forests, &o.known_wmd, &o.camps, &o.wars, &o.revived})
        message_stream::WriteArray(out, *slots);
    for (auto d : {&h.drought, &h.flood, &h.storm, &h.volcano}) {
        Write(out, d->fertility);
        Write(out, d->tiles);
        Write(out, d->population);
        Write(out, d->units);
    }
    return out;
}

// Linux XP2 RVA 0x2b7cb00
std::istream& PlayerStatsStream::ReadStats(std::istream& in) const {
    check_state(*this);
    const Id version = take<Id>(in);
    state.Reset();
    auto& h = state.history;
    Read(in, state.player->max_melee);
    Read(in, state.player->max_ranged);
    Read(in, h.max_bombard);
    Read(in, h.military);
    auto field = [&](Id& value, Id since) {
        if (version >= since) Read(in, value);
        else value = 0;
    };
    field(h.gold_strength, 9);
    field(h.strength[1], 8);
    field(h.strength[2], 4);
    field(h.strength[0], 4);
    field(h.barbarians, 2);
    field(h.camps, 15);
    field(state.score->tiles_pillaged, 6);
    field(h.city_hits, 5);
    field(h.revolted, 16);
    field(h.annexed, 19);
    field(h.lost_disloyalty, 17);
    field(h.gained_disloyalty, 17);
    field(h.alliances, 17);
    field(h.emergency_alliances, 17);
    field(h.levy_gold, 22);
    field(h.emergencies, 22);
    field(h.governors, 17);
    field(h.assignments, 17);

    if (version >= 20 && version <= 26) {
        auto points = take<Hash>(in);
        if (version <= 25) points <<= 1;
        state.congress.victory_points_q8 = Id(points << 8);
    } else if (version >= 27) {
        LoadTracked(in, VictoryPoints());
    }
    field(h.previous_favor, 23);
    field(h.current_favor, 23);
    field(h.favor_gains, 25);
    field(h.science_q8, 21);
    field(h.science_per_turn_q8, 21);
    ReadUnits(in);
    ReadVersionedProjects(in, version, 3, 0);
    if (version >= 18) {
        for (auto n = take<Hash>(in); n; --n) state.lost_plots.push_back(take<Id>(in));
    }
    ReadVersionedYields(in, version, 7, 0);

    auto slots = [&](stats::Observations::Slots& values, Id since) {
        if (version < since) return;
        if (take<Hash>(in) != values.size())
            throw std::invalid_argument("unexpected statistics player count");
        for (auto& value : values) Read(in, value);
    };
    auto& o = h.observations;
    slots(o.removed, 10);
    slots(o.parks, 10);
    slots(o.forests, 11);
    slots(o.known_wmd, 12);
    slots(o.camps, 13);
    slots(o.wars, 14);
    slots(o.revived, 26);
    for (auto d : {&h.drought, &h.flood, &h.storm, &h.volcano}) {
        field(d->fertility, 24);
        field(d->tiles, 24);
        field(d->population, 24);
        field(d->units, 24);
    }
    return in;
}

} // namespace c6::initialization
