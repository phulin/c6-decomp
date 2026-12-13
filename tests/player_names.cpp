#include "c6/player_names.hpp"
#include "c6/array_stream.hpp"
#include "c6/player_bonuses.hpp"
#include "c6/player_stream.hpp"
#include "construction_fixture.hpp"

#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>

namespace {
using namespace c6;
namespace init = initialization;
using init::Id;
using init::Hash;
using message_stream::Write;
using Counts = std::vector<std::int16_t>;

void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

template<class Error>
void reject(auto action) {
    try { action(); }
    catch (const Error&) { return; }
    throw std::runtime_error("accepted invalid input");
}

struct Fixture : test::ConstructionFixture {
    const std::vector<std::string> keys{"One", "Two", "One"};
    init::NameManager names{grants, 0, keys};
    init::GrantPlayer& state = grants.State(0);
    Fixture() {
        config.slots[0] = init::Slot{3, 20, 30, init::major};
        game.players[0].id = 0;
        state.names = {{true, false}, {false, false}, {false, true}};
        gameplay.Initialize(591941);
        map_rng.Initialize(81);
    }
    void no_draws() const {
        check(!gameplay.calls && !map_rng.calls && gameplay.seed == 591941 && map_rng.seed == 81,
              "unexpected RNG draw");
    }
};

void lifecycle() {
    Fixture f;
    auto& names = f.names;
    auto& counts = f.state.name_counts;
    check(names.owner == 0 && &names.grants == &f.grants && counts.empty(), "bound name manager");
    counts = {3, 1, 9, 5};
    names.Initialize();
    check(names.archive_id == 0x160000 && counts == Counts(3), "clear usage before padding");
    counts = {-1, 2};
    names.PadNameUsageCount();
    check(counts == Counts{-1, 2, 0}, "extend existing signed counts");
    counts.push_back(11);
    names.PadNameUsageCount();
    names.Uninitialize();
    check(names.archive_id == init::none && counts == Counts{-1, 2, 0, 11}, "preserve extra entries");
    f.config.slots[0].level = init::free_cities;
    names.Initialize();
    check(counts.empty(), "non-major initialization");
    f.config.slots[0].level = init::major;
    f.config.slots[0].civilization = init::none;
    names.PadNameUsageCount();
    check(counts.empty(), "no civilization definition");
    f.no_draws();
}

void lookup() {
    Fixture f;
    auto& names = f.names;
    names.Initialize();
    check(std::string_view(names.GetCitizenNameFromIndex(1)) == "Two" &&
          !*names.GetCitizenNameFromIndex(-1) && !*names.GetCitizenNameFromIndex(3), "index bounds");
    check(names.GetIndexFromCitizenName("One") == 0 && names.GetIndexFromCitizenName("Two") == 1 &&
          names.GetIndexFromCitizenName("one") == -1, "first case-sensitive match");
    reject<std::invalid_argument>([&] { (void)names.GetIndexFromCitizenName(nullptr); });
    f.no_draws();
    check(std::string_view(names.GetNextCitizenName(3)) == "One" && f.state.name_counts == Counts{1, 0, 0} &&
          f.gameplay.calls == 1 && f.gameplay.seed == 2931538842u, "single filtered name still draws");
    f.state.names.clear();
    check(!*names.GetNextCitizenName(0) && f.gameplay.calls == 1 && !f.map_rng.calls, "empty pool");
}

void versions() {
    Fixture f;
    auto& values = f.state.name_counts;
    values = {-1, 256, -32768};
    std::stringstream wire;
    check(&(wire << f.names) == &wire && wire.str() == std::string(
        "\x02\0\0\0\x03\0\0\0\x03\0\0\0\xff\xff\0\x01\0\x80", 18), "version 2 field widths");
    values.clear();
    check(&(wire >> f.names) == &wire && values == Counts{-1, 256, -32768}, "restore signed usage");
    std::stringstream legacy;
    Write(legacy, 1);
    Write(legacy, 2);
    message_stream::WriteArray(legacy, Counts{31, 32});
    Write(legacy, 1);
    message_stream::WriteArray(legacy, Counts{17, 12});
    legacy.put('!');
    legacy >> f.names;
    check(values == Counts{17, 0, 0} && legacy.get() == '!', "legacy vector and excess data consumed");
    std::stringstream short_array;
    Write(short_array, 3);
    Write(short_array, 4);
    message_stream::WriteArray(short_array, Counts{1, 2});
    short_array >> f.names;
    check(values == Counts{1, 2, 0, 0}, "short inner count and larger saved catalog");
    std::stringstream invalid;
    Write(invalid, 2);
    Write(invalid, -1);
    reject<std::invalid_argument>([&] { invalid >> f.names; });
    check(values.empty(), "clear before length failure");
    std::istringstream truncated(wire.str().substr(0, 17));
    reject<std::runtime_error>([&] { truncated >> f.names; });
    f.no_draws();
}

void player_body() {
    Fixture f;
    f.game.InitializePlayerManager();
    auto& owner = *f.game.ManagerInitializePlayer(0, -1);
    init::PlayerStream stream{f.config};
    init::Player::Formations groups(0);
    player_effects::Bonuses bonuses{owner};
    std::vector<Id> goodies;
    init::PlayerRecords records{groups, goodies, bonuses};
    records.name_manager = &f.names;
    f.state.name_counts = {2, 7, 4};
    using Part = init::PlayerPart;
    std::stringstream wire;
    auto write = [](Part part, auto& out, const auto&) {
        check(part != Part::names, "delegated name writer");
        Write(out, part);
        return true;
    };
    stream.WritePlayer(wire, owner, records, write);
    f.state.name_counts.clear();
    stream.ReadPlayer(wire, owner, records, [](Part part, auto& in, auto&) {
        Part actual;
        message_stream::Read(in, actual);
        return part == actual && part != Part::names;
    });
    check(f.state.name_counts == Counts{2, 7, 4} && wire.peek() == EOF, "bound player names");
    init::NameManager other(f.grants, 1);
    records.name_manager = &other;
    reject<std::invalid_argument>([&] { stream.WritePlayer(wire, owner, records, write); });
    f.no_draws();
}

void archived(const std::filesystem::path& root) {
    const auto granary = root / "linux-granary-growth/native-1/action";
    const auto campus = root / "linux-small-city-campus/frozen-fc3f6b70/source/artifacts/native-small-city-campus-1/action";
    int total = 0, bytes = 0;
    auto compare = [&](const auto& path, int owner, int districts) {
        std::ifstream file(path, std::ios::binary);
        if (!file) throw std::runtime_error("missing player archive " + path.string());
        const std::string data(std::istreambuf_iterator<char>(file), {});
        std::ostringstream marker;
        for (int v : {8, 0x10001, 16, districts ? 8 : 0, districts}) Write(marker, v);
        const auto start = data.find(marker.str());
        check(start != std::string::npos && data.find(marker.str(), start + 1) == std::string::npos,
              "unique district header");
        const auto offset = start + (districts == 0 ? 1228 : districts == 1 ? 1683 : 2106);
        const int size = owner < 2 ? 92 : 12;
        auto body = data.substr(offset, size);
        std::istringstream in(body);
        std::ostringstream out;
        Fixture f;
        f.state.names.clear();
        in >> f.names;
        out << f.names;
        check(in.peek() == EOF && out.str() == body, "archived name counters");
        f.no_draws();
        ++total;
        bytes += size;
    };
    for (int id : {0, 1, 62, 63}) {
        const auto suffix = "-player-" + std::to_string(id) + "-0.bin";
        for (const auto* label : {"before", "granary-round-1/after", "after"})
            compare(granary / (label + suffix), id, !id);
        for (const auto* label : {"before", "after", "city-campus-before"})
            compare(campus / (label + suffix), id, !id && std::string_view(label) != "before");
        for (const auto* label : {"city-campus-selected", "city-campus-completed"})
            compare(campus / (label + suffix), id, id ? 0 : 2);
    }
    std::cout << total << " player name components, " << bytes << " bytes matched\n";
}
} // namespace

int main(int argc, char** argv) {
    try {
        lifecycle();
        lookup();
        versions();
        player_body();
        if (argc == 2) archived(argv[1]);
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}

#if 0 // XP2 scaffold
// GameCore::Player::NameManager
// XP2 test 0x2b33f50
void test_0x2b33f50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2b33f50";
}
#endif // XP2 scaffold
