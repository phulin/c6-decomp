#include "GameAttribute.hpp"
#include "Serialization/PlayerStatsStream.hpp"

#include "Serialization/MessageStream.hpp"
#include "GameCore/Player/Bonuses.hpp"
#include "Serialization/PlayerStream.hpp"
#include "GameCore/Quests/Upkeep.hpp"
#include "ConstructionFixture.hpp"

#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>

namespace {
using Q8 = FixedPointT<8>;
using namespace Simulation;
namespace init = Simulation::Initialization;
using init::Id;
using init::Hash;
using init::PlayerStatsStream;
using MessageStream::Write;
using MessageStream::Read;
using Values = std::vector<Id>;
constexpr Hash units[]{0xdef04321u, 101}, projects[]{102, 103}, yield_keys[]{104, 105};

void check(bool result, const char* message) {
    if (!result) throw std::runtime_error(message);
}

template<class Error, class F>
void reject(F call) {
    try { call(); }
    catch (const Error&) { return; }
    throw std::runtime_error("statistics operation unexpectedly accepted");
}

struct Fixture : Test::ConstructionFixture {
    init::GrantPlayer& owner = grants.State(0);
    GameCore::Player::Congress congress;
    Score::Player score;
    std::vector<Stats::UnitDefinition> definitions;
    GameCore::Player::Stats state;
    PlayerStatsStream codec;

    Fixture(std::span<const Hash> u = units, std::span<const Hash> p = projects,
            std::span<const Hash> y = yield_keys)
        : definitions(u.size()), state{owner.treasury, congress, {}, {}, definitions, y.size(), p.size()},
          codec{state, {u}, {p}, {y}} {
        gameplay.Initialize(4545);
        score.id = congress.id = 0;
        state.score = &score;
        owner.statistics = congress.statistics = &state;
        state.Initialize(owner, false);
        state.science_changed = [&](Id) { gameplay.Get(100); };
        state.diplomatic_changed = [&](Id, Id, bool) { gameplay.Get(100); };
    }
    void unchanged() const {
        check(gameplay.seed == 4545 && gameplay.calls == 0 && gameplay.resets == 0, "unexpected gameplay RNG use");
    }
};

template<class... T>
std::string fields(T... values) {
    std::ostringstream out;
    (Write(out, values), ...);
    return out.str();
}

void arrays() {
    Fixture f;
    auto& c = f.codec;
    auto& s = f.state;
    check(c.yield_array.YieldIndex(0) == 0 && c.yield_array.YieldIndex(105) == 1 && c.yield_array.YieldIndex(999) == -1, "yield resolution");
    s.constructed = {1, -2};
    s.projects.counts = {3, 4};
    s.yields_q8 = {-257, INT32_MAX};
    std::ostringstream out;
    check(c.WriteUnits(out) && c.WriteProjects(out) && c.yield_array.WriteYields(out, s.yields_q8) &&
          out.str() == fields(2, units[0], 1, units[1], -2, 2, 102, 3, 103, 4, 2, 104, -257, 105, INT32_MAX),
          "write in collection order");
    std::istringstream in(fields(3, 101, 20, 999, 31, 1, -8,
                                3, 0, 2, 102, 10, 999, 42,
                                3, 999, 11, 105, 22, 105, INT32_MIN));
    check(c.ReadUnits(in) && c.ReadProjects(in) && c.yield_array.ReadYields(in, s.yields_q8) && in.peek() == EOF &&
          s.constructed == Values{1, -8} && s.projects.counts == Values{10, 4} &&
          s.yields_q8 == Values{-257, INT32_MIN}, "unknown keys consumed, duplicates overwrite, missing untouched");

    std::istringstream versioned(fields(1, 103, 37, 1, 0, -45));
    check(c.ReadVersionedProjects(versioned, 2, 3, 12) && c.ReadVersionedYields(versioned, 6, 7, 77) &&
          versioned.tellg() == 0 && s.projects.counts == Values{12, 12} && s.yields_q8 == Values{77, 77},
          "default old collections without consuming input");
    check(c.ReadVersionedProjects(versioned, 3, 3, 0) && c.ReadVersionedYields(versioned, 7, 7, 0) &&
          versioned.peek() == EOF && s.projects.counts == Values{12, 37} && s.yields_q8 == Values{-45, 77},
          "versioned collection overlays");
    s.constructed.clear();
    s.projects.counts.clear();
    s.yields_q8.clear();
    reject<std::invalid_argument>([&] { c.WriteUnits(out); });
    reject<std::invalid_argument>([&] { c.WriteProjects(out); });
    reject<std::invalid_argument>([&] { c.yield_array.WriteYields(out, s.yields_q8); });
    reject<std::invalid_argument>([&] { c.ReadUnits(in); });
    reject<std::invalid_argument>([&] { c.ReadProjects(in); });
    reject<std::invalid_argument>([&] { c.yield_array.ReadYields(in, s.yields_q8); });
    reject<std::invalid_argument>([&] { c.ReadVersionedProjects(in, 2, 3, 0); });
    reject<std::invalid_argument>([&] { c.ReadVersionedYields(in, 6, 7, 0); });
    f.unchanged();
}

void attributes() {
    // A native XP2 attribute contains its own version, then two tracked
    // values. The priority precedes the unsigned ID in each step.
    ::GameAttribute value(true, Q8::FromRaw(-1025), Q8::FromRaw(6400));
    auto& base = value.Base();
    base.SetMaxValue(Q8::FromRaw(-1000));
    base.SetMinValue(Q8::FromRaw(-800));
    value.Modifier().SetMaxValue(Q8::FromRaw(3200));
    base.ReserveSteps(6);
    check(base.Steps().capacity() >= 6, "reserve enabled");
    ::TrackedValue child(true, Q8::FromRaw(-50));
    child.SetMinValue(Q8::FromRaw(-23));
    child.AddStep(99, -3, {});
    Localization::String label;
    label.base = {std::shared_ptr<char>(new char[5]{'x', 'L', 'O', 'C', 0}, std::default_delete<char[]>{}), 5, 1, 3};
    auto& arg = label.arguments.emplace_back();
    arg.kind = 1;
    arg.integer = -9;
    arg.name = "N";
    base.AddStep(std::move(child), 0xfedc1234u, -2, std::move(label));
    check(child.Value().raw == -23 && child.Steps().size() == 1 && label.base.buffer,
          "named step operands copied");
    base.AddStep(::TrackedValue(true, {}), 12, -4, {});
    base.ShrinkToFit();
    const auto& view = value;
    check(view.Base().Steps().size() == 1 && view.Base().Value().raw == -800 &&
          view.Modifier().Value().raw == 3200 && view.Value().raw == -900, "clamp order and percentage");
    const auto emptyLabel = fields(UINT32_MAX, std::uint8_t{1}, 0, std::uint8_t{}, std::uint8_t{});
    const auto key = fields(UINT32_MAX, std::uint8_t{1}, 3) + "LOC" +
        fields(std::uint8_t{1}, std::uint8_t{1}, -9, std::uint8_t{1}, 0, std::uint8_t{1}, 1) + "N";
    const auto first = fields(1, -1048, true, true, -800, true, -1000, 1, -2, 0xfedc1234u) + key +
        fields(1, -50, true, true, -23, false, 1, -3, 99) + emptyLabel + fields(1, 0, false, false, false, 0);
    const auto bytes = fields(1) + first + fields(1, 6400, true, false, true, 3200, 0);
    std::ostringstream out;
    check(&(out << value) == &out && out.str() == bytes, "attribute bytes and stream identity");
    ::GameAttribute read(false, {}, {});
    std::istringstream in(bytes + fields(0, 101));
    check(&(in >> read) == &in && read.Value().raw == -900, "read attribute");
    in >> read;
    const auto& restored = std::get<1>(read.Base().Steps().at(0));
    check(in.tellg() == std::streampos(bytes.size() + 4) && read.Value().raw == -900 &&
          restored.arguments.at(0).integer == -9 && restored.arguments[0].name == "N" &&
          std::string(restored.base.buffer.get(), restored.base.length) == "LOC", "version gate and label");
    ::GameAttribute copy(read);
    ::GameAttribute assigned(false, {}, {});
    assigned = copy;
    ::GameAttribute moved(std::move(copy));
    read = std::move(moved);
    check(copy.Base().Steps().empty() && copy.Base().Value().raw == -1048 &&
          moved.Base().Steps().empty() && moved.Modifier().Value().raw == 6400,
          "move clears bounds and transfers steps without clearing totals");
    std::ostringstream again;
    again << assigned << read;
    check(again.str() == bytes + bytes && assigned.Base().Steps().data() != read.Base().Steps().data(),
          "independent vectors and round trip");
    std::istringstream append(first + fields(1, 17, false, false, false, 0));
    append >> read.Base() >> read.Base();
    check(read.Base().Steps().size() == 2 && !read.Base().IncludeSteps() && read.Base().Value().raw == -800,
          "steps append and existing bounds survive absent flags");
    std::istringstream shortInput(first.substr(0, first.size() - 1));
    reject<std::runtime_error>([&] { shortInput >> read.Base(); });
    check(read.Base().Steps().size() == 2, "short nested record never appended");
    ::TrackedValue disabled(false, Q8::FromRaw(INT32_MAX));
    disabled.ReserveSteps(10);
    disabled.AddStep(::TrackedValue(true, Q8::FromRaw(1)), 11, 0, {});
    disabled.AddStep(12, 0, {});
    check(disabled.Value().raw == INT32_MIN && !disabled.Steps().capacity(), "disabled tracking still adds");
    base.AddStep(22, -2, {});
    base.AddStep(23, 4, {});
    check(std::get<2>(base.Steps()[0]) == 22 && std::get<2>(base.Steps()[2]) == 23,
          "lower bound puts ties before earlier entries");
    ::TrackedValue details(true, {});
    Localization::String nested;
    for (unsigned kind : {0u, 2u, 3u, 4u, 5u}) {
        auto& a = nested.arguments.emplace_back();
        a.kind = kind;
        if (kind == 2) a.longInteger = -0x123456789L;
        if (kind == 3) a.single = -1.5f;
        if (kind == 4) a.real = 13.25;
        if (kind == 5) a.text = std::make_shared<Localization::String>(label);
    }
    details.AddStep(0, 0, std::move(nested));
    std::stringstream labels;
    labels << details;
    ::TrackedValue restoredSteps(false, {});
    labels >> restoredSteps;
    const auto& args = std::get<1>(restoredSteps.Steps().at(0)).arguments;
    check(args.size() == 5 && args[0].kind == 0 && args[1].longInteger == -0x123456789L &&
          args[2].single == -1.5f && args[3].real == 13.25 && args[4].text->arguments.at(0).name == "N",
          "all current writer argument tags");
}

void tracked() {
    Fixture f;
    auto& c = f.codec;
    auto root = c.VictoryPoints();
    root.total_q8 = INT32_MAX;
    root.minimum_q8 = -20;
    root.maximum_q8 = 48;
    root.include_steps = false;
    root.steps = {{42, {-27, -17}, -7, true, {{42, {100, {}, 99}, 3}}}, {42, {11}, 8}};
    std::ostringstream missing;
    reject<std::logic_error>([&] { c.SaveTracked(missing, root); });

    // Placeholder for the host-owned label field. The repeated ID must not
    // cause a merge, even when the include flag is false.
    c.write_label = [](auto& out, const auto& step) { Write(out, Id(100 + step.priority)); };
    const auto expected = fields(1, INT32_MAX, false, true, -20, true, 48, 2,
        -7, 42, 93, 1, -27, true, true, -17, false, 1,
        3, 42, 103, 1, 100, true, false, true, 99, 0,
        8, 42, 108, 1, 11, true, false, false, 0);
    std::ostringstream out;
    c.SaveTracked(out, root);
    check(out.str() == expected, "tracked priority, ID, label, nested tracked value");
    f.state.Reset();
    std::istringstream missing_input(expected);
    reject<std::logic_error>([&] { c.LoadTracked(missing_input, root); });
    check(root.steps.empty() && root.total_q8 == INT32_MAX, "append only complete steps");
    c.read_label = [](auto& in, const auto& step) {
        Id label;
        Read(in, label);
        check(label == 100 + step.priority, "label callback order");
    };
    root.steps = {{1, {22}}};
    std::istringstream in(expected + fields(1, 77, true, false, false, 0, 0));
    c.LoadTracked(in, root);
    check(!root.include_steps && root.steps.size() == 3 && root.steps[0].source == 1 &&
          root.steps[1].source == 42 && root.steps[1].points.Value() == -17 &&
          root.steps[1].steps.at(0).points.Value() == 99 && root.steps[2].priority == 8 &&
          root.total_q8 == INT32_MAX, "append in stream order, preserve raw nested bounds");
    c.LoadTracked(in, root);
    check(root.total_q8 == 77 && root.include_steps && root.minimum_q8 == -20 &&
          root.maximum_q8 == 48 && root.steps.size() == 3, "absent fields retain earlier state");
    c.LoadTracked(in, root);
    check(in.peek() == EOF && root.total_q8 == 0 && root.include_steps &&
          root.maximum_q8 == 48 && root.steps.size() == 3, "pre-v1 tracked defaults");
    std::istringstream invalid(fields(1, 0, false, false, false, -1));
    reject<std::invalid_argument>([&] { c.LoadTracked(invalid, root); });
    reject<std::length_error>([&] { c.SaveTracked(out, root, 65); });
    reject<std::length_error>([&] { c.LoadTracked(in, root, 65); });
    f.unchanged();
}

// Independent annotated field positions, with a different value for every
// scalar so an order change cannot hide behind symmetric read/write code.
std::string record(Id version, Id legacy = -3) {
    constexpr Id since[]{1, 1, 1, 1, 9, 8, 4, 4, 2, 15, 6, 5, 16, 19, 17, 17, 17, 17, 22, 22, 17, 17};
    std::ostringstream out;
    Write(out, version);
    Id n = 0;
    for (Id first : since) {
        ++n;
        if (version >= first) Write(out, n);
    }
    if (version >= 27) out << fields(1, -123, false, true, -11, false, 0);
    else if (version >= 20) Write(out, legacy);
    if (version >= 23) out << fields(23, 24);
    if (version >= 25) Write(out, 25);
    if (version >= 21) out << fields(-265, 27);
    out << fields(2, units[0], 28, units[1], 29);
    if (version >= 3) out << fields(2, 102, 30, 103, 31);
    if (version >= 18) out << fields(3, -1, 33, 33);
    if (version >= 7) out << fields(2, 104, -34, 105, 35);
    Id base = 0;
    for (Id first : {10, 10, 11, 12, 13, 14, 26}) {
        base += 100;
        if (version < first) continue;
        Write(out, 64);
        for (Id i = 0; i < 64; ++i) Write(out, Id(base + i));
    }
    if (version >= 24)
        for (Id i = 0; i < 16; ++i) Write(out, Id(800 + i));
    return out.str();
}

void versions() {
    Fixture f;
    auto& s = f.state;
    auto& c = f.codec;
    auto& h = s.history;
    for (Id v = 27; v >= 1; --v) {
        const auto bytes = record(v);
        std::istringstream in(bytes + "!");
        c.ReadStats(in);
        check(in.get() == '!' && s.GetMaxMeleeStrengthTrained() == 1 && f.owner.max_ranged == 2 &&
              h.max_bombard == 3 && h.military == 4 && h.gold_strength == (v >= 9 ? 5 : 0) &&
              s.GetMilitaryStrength(1, true) == (v >= 8 ? 6 : 0) &&
              s.GetMilitaryStrength(2, true) == (v >= 4 ? 7 : 0) &&
              s.GetMilitaryStrength(0, true) == (v >= 4 ? 8 : 0), "strength order and version gates");
        check(h.barbarians == (v >= 2 ? 9 : 0) && h.camps == (v >= 15 ? 10 : 0) &&
              f.score.tiles_pillaged == (v >= 6 ? 11 : 0) && h.city_hits == (v >= 5 ? 12 : 0) &&
              h.revolted == (v >= 16 ? 13 : 0) && h.annexed == (v >= 19 ? 14 : 0) &&
              h.lost_disloyalty == (v >= 17 ? 15 : 0) && h.gained_disloyalty == (v >= 17 ? 16 : 0) &&
              h.alliances == (v >= 17 ? 17 : 0) && h.emergency_alliances == (v >= 17 ? 18 : 0) &&
              h.levy_gold == (v >= 22 ? 19 : 0) && h.emergencies == (v >= 22 ? 20 : 0) &&
              h.governors == (v >= 17 ? 21 : 0) && h.assignments == (v >= 17 ? 22 : 0), "history counters");
        check(s.GetDiplomaticVictoryPoints() == (v == 27 ? -123 : v == 26 ? -768 : v >= 20 ? -1536 : 0) &&
              h.include_diplomatic_steps == (v < 27) && h.diplomatic_minimum_q8.has_value() == (v == 27) &&
              h.diplomatic_steps.empty() && s.GetNewFavor() == (v >= 23 ? 1 : 0) &&
              h.favor_gains == (v >= 25 ? 25 : 0) && s.GetScienceVictoryPoints() == (v >= 21 ? -265 : 0) &&
              s.GetScienceVictoryPointsPerTurn() == (v >= 21 ? 27 : 0), "favor and victory point migrations");
        check(s.constructed == Values{28, 29} && s.projects.counts == (v >= 3 ? Values{30, 31} : Values(2)) &&
              s.lost_plots == (v >= 18 ? Values{-1, 33, 33} : Values{}) && s.GetYield(0, true) == (v >= 7 ? -34 : 0),
              "keyed defaults and lost wonder plots");
        const auto& o = h.observations;
        check(o.removed[63] == (v >= 10 ? 163 : 0) && o.parks[1] == (v >= 10 ? 201 : 0) &&
              o.forests[2] == (v >= 11 ? 302 : 0) && o.known_wmd[3] == (v >= 12 ? 403 : 0) &&
              o.camps[4] == (v >= 13 ? 504 : 0) && o.wars[5] == (v >= 14 ? 605 : 0) &&
              o.revived[6] == (v >= 26 ? 706 : 0), "observation vectors");
        check(h.drought.fertility == (v >= 24 ? 800 : 0) && h.flood.tiles == (v >= 24 ? 805 : 0) &&
              h.storm.population == (v >= 24 ? 810 : 0) && h.volcano.units == (v >= 24 ? 815 : 0),
              "damage order");
        if (v == 27) {
            std::ostringstream out;
            c.WriteStats(out);
            check(out.str() == bytes, "version 27 writer matches positional fixture");
            s.AddDiplomaticStep(222, 5, 123);
            check(!s.GetDiplomaticVictoryPoints() && h.diplomatic_steps.empty(), "loaded include flag");
        }
    }
    std::istringstream wrap(record(25, 0x40000001));
    c.ReadStats(wrap);
    check(s.GetDiplomaticVictoryPoints() == 512, "wrapping historical conversion");
    f.unchanged();
}

void failures() {
    Fixture f;
    auto& c = f.codec;
    const auto bytes = record(27);
    for (std::size_t i = 0; i < bytes.size(); ++i) {
        std::istringstream short_input(bytes.substr(0, i));
        reject<std::runtime_error>([&] { c.ReadStats(short_input); });
    }
    std::string invalid = bytes;
    invalid.replace(invalid.size() - 64 - 7 * 260, 4, fields(63));
    std::istringstream wrong_size(invalid);
    reject<std::invalid_argument>([&] { c.ReadStats(wrong_size); });
    std::istringstream input(bytes);
    std::ostringstream output;
    f.state.score = nullptr;
    reject<std::invalid_argument>([&] { c.WriteStats(output); });
    reject<std::invalid_argument>([&] { c.ReadStats(input); });
    check(input.tellg() == 0 && output.str().empty(), "invalid binding stops before stream access");
    f.state.score = &f.score;
    f.state.history.governors = 42;
    std::istringstream truncated(fields(27, -7));
    reject<std::runtime_error>([&] { c.ReadStats(truncated); });
    check(f.owner.max_melee == -7 && f.owner.max_ranged == 0 && f.state.history.governors == 0,
          "reset precedes in-order, non-atomic reads");
    f.unchanged();
}

void player_body() {
    Fixture f;
    f.game.InitializePlayerManager();
    auto& player = *f.game.AllocateInstance(0);
    player.game = &f.game;
    GameCore::Player::Influence influence;
    GameCore::Player::Resources resources{Economic{100}, {}};
    PlayerUpkeep upkeep{f.techs, f.owner.techs, f.owner.treasury, f.culture, f.owner.culture, influence, resources};
    upkeep.stats = &f.state;
    player.upkeep = &upkeep;
    init::PlayerStream stream{f.config};
    GameCore::Player::Instance::Formations groups(0);
    GameCore::Player::Bonuses bonuses{player};
    Values goodies;
    init::PlayerRecords records{groups, goodies, bonuses};
    records.stats_stream = &f.codec;
    using Part = init::PlayerPart;
    std::stringstream wire;
    auto writer = [](Part part, auto& out, const auto&) {
        check(part != Part::stats, "stats writer delegated");
        Write(out, part);
        return true;
    };
    auto& h = f.state.history;
    h.science_q8 = 256;
    h.science_per_turn_q8 = 65;
    f.owner.max_melee = 33;
    f.score.tiles_pillaged = 4;
    stream.WritePlayer(wire, player, records, writer);
    f.state.Reset();
    stream.ReadPlayer(wire, player, records, [&](Part part, auto& in, auto& p) {
        Part marker;
        Read(in, marker);
        if (part == Part::resources) check(!h.science_q8, "stats read too early");
        if (part == Part::techs) check(p.GetStats()->GetScienceVictoryPoints() == 256, "stats read too late");
        return part != Part::stats && part == marker;
    });
    check(wire.peek() == EOF && f.owner.max_melee == 33 && f.score.tiles_pillaged == 4,
          "restore live fields before listener initialization");
    f.unchanged();
    f.state.science_changed = {};
    player.EditStats()->DoTurnActivate();
    check(h.science_q8 == 321, "turn activation advances loaded victory points");
    f.congress.id = 1;
    std::ostringstream bad;
    reject<std::invalid_argument>([&] { stream.WritePlayer(bad, player, records, writer); });
    check(bad.str().empty(), "owner mismatch before prefix");
    f.unchanged();
}

// Only this offline check uses record offsets. Recover the current catalog
// from the first Stats record, then scan for matching unit-table headers.
std::string file(const std::filesystem::path& path) {
    std::ifstream input(path, std::ios::binary);
    if (!input) throw std::runtime_error("missing archive " + path.string());
    std::ostringstream out;
    out << input.rdbuf();
    return out.str();
}

void archived(const std::filesystem::path& root) {
    const auto current = file(root / "linux-placement-metadata/native-1/before.bin");
    constexpr std::size_t first = 5002571;
    const auto catalog = [&](std::size_t offset, Hash count) {
        std::istringstream in(current.substr(first + offset, 4 + 8 * count));
        Hash n;
        Read(in, n);
        check(n == count, "current definition count");
        std::vector<Hash> result(n);
        for (auto& key : result) {
            Read(in, key);
            in.ignore(4);
        }
        return result;
    };
    const auto u = catalog(127, 116), p = catalog(1059, 34), y = catalog(1347, 6);
    Fixture f(u, p, y);
    std::vector<std::string> canonical;
    auto compare = [&](const std::string& core, bool reference, bool old) {
        const auto header = fields(old ? 114 : 116, u.front());
        const auto version = fields(old ? 23 : 27);
        const std::size_t prefix = old ? 112 : 127;
        std::size_t total = 0, count = 0;
        for (auto i = core.find(header, prefix); i != std::string::npos; i = core.find(header, i + 1)) {
            const auto start = i - prefix;
            if (core.compare(start, 4, version) != 0) continue;
            std::istringstream in(core.substr(start, 4096));
            f.codec.ReadStats(in);
            const auto size = std::size_t(in.tellg());
            total += size;
            std::ostringstream out;
            f.codec.WriteStats(out);
            if (!old) check(out.str() == core.substr(start, size), "current stats bytes");
            if (reference) canonical.push_back(out.str());
            else check(out.str() == canonical.at(count), "migration to current stats bytes");
            if (!count) {
                check(start == (old ? 4957341 : first) && size == (old ? 2888 : 3283) &&
                      f.state.GetMilitaryStrength(-1, false) == 1494 &&
                      f.state.GetNumUnitsConstructed(0) == 11 && f.state.GetYield(0, true) == 130048 &&
                      f.state.lost_plots == Values{4839, 5795} && f.state.GetNewFavor() == 3,
                      "first archived component extent and live state");
            }
            ++count;
        }
        check(count == 43 && total == (old ? 124064 : 141049), "archived Stats coverage");
        std::cout << "Matched " << count << " Stats v" << (old ? 23 : 27) << " records (" << total << " bytes)\n";
        f.unchanged();
    };
    compare(current, true, false);
    compare(file(root / "linux-military-initialization/native-3/save.bin"), false, false);
    compare(file(root / "saves/xp2-gamecore-stream.bin"), false, true);
}
} // namespace

int main(int argc, char** argv) {
    arrays();
    tracked();
    attributes();
    versions();
    failures();
    player_body();
    if (argc == 2) archived(argv[1]);
}
