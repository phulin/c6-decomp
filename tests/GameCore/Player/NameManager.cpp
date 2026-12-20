#include <algorithm>
#include "GameCore/Player/NameManager.hpp"
#include "Serialization/ArrayStream.hpp"
#include "GameCore/Player/Bonuses.hpp"
#include "Serialization/PlayerStream.hpp"
#include "ConstructionFixture.hpp"

#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>

namespace {
using namespace Simulation;
namespace init = Initialization;
using init::Id;
using init::Hash;
using MessageStream::Write;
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

struct Fixture : Test::ConstructionFixture {
    const std::vector<std::string> keys{"One", "Two", "One"};
    init::GrantPlayer& state = grants.State(0);
    GameCore::Player::NameManager& names = *state.name_manager;
    Fixture() {
        names.keys = keys;
        config.slots[0] = GameCore::Configuration::Player::Instance{3, 20, 30, init::major};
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

void set_counts(GameCore::Player::NameManager::Counts& counts, const Counts& values) {
    counts.resize(values.size());
    std::ranges::copy(values, counts.begin());
}

void lifecycle() {
    Fixture f;
    struct Observer final : ArchiveSync {
        bool released = false, detached = false;
        void Release(FAutoArchive&, const FAutoArchive::Variable& field) noexcept override {
            const auto& usage = *static_cast<const GameCore::Player::NameManager::Counts*>(field.value);
            released = field.name == "m_aiCitizenNameUsageCount" && field.dirty &&
                       usage.size() == 3 && usage[1] == -7;
        }
        void Detach(FAutoArchive& archive) noexcept override {
            detached = released && archive.variables.empty() && archive.GetID() == 0x160000;
        }
    } observer;
    {
        GameCore::Player::NameManager owned(f.grants, 0, &f.game.players[0], &observer);
        owned.Initialize();
        owned.EditUsageCounts()[1] = -7;
    }
    check(observer.detached && f.names.UsageCounts().empty(), "release live usage before archive detach");
    auto& names = f.names;
    auto& counts = f.names.EditUsageCounts();
    check(names.owner == 0 && &names.grants == &f.grants && counts.empty(), "bound name manager");
    set_counts(counts, {3, 1, 9, 5});
    names.Initialize();
    check(names.m_syncArchive.GetID() == 0x160000 && std::ranges::equal(counts, Counts(3)), "clear usage before padding");
    set_counts(counts, {-1, 2});
    names.PadNameUsageCount();
    check(std::ranges::equal(counts, Counts{-1, 2, 0}), "extend existing signed counts");
    counts.push_back(11);
    names.PadNameUsageCount();
    names.Uninitialize();
    check(names.m_syncArchive.GetID() == init::none && std::ranges::equal(counts, Counts{-1, 2, 0, 11}), "preserve extra entries");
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
    check(std::string_view(names.GetNextCitizenName(3)) == "One" && std::ranges::equal(f.names.UsageCounts(), Counts{1, 0, 0}) &&
          f.gameplay.calls == 1 && f.gameplay.seed == 2931538842u, "single filtered name still draws");
    f.state.names.clear();
    check(!*names.GetNextCitizenName(0) && f.gameplay.calls == 1 && !f.map_rng.calls, "empty pool");
}

void versions() {
    Fixture f;
    auto& values = f.names.EditUsageCounts();
    set_counts(values, {-1, 256, -32768});
    std::stringstream wire;
    check(&(wire << f.names) == &wire && wire.str() == std::string(
        "\x02\0\0\0\x03\0\0\0\x03\0\0\0\xff\xff\0\x01\0\x80", 18), "version 2 field widths");
    values.clear();
    check(&(wire >> f.names) == &wire && std::ranges::equal(values, Counts{-1, 256, -32768}), "restore signed usage");
    std::stringstream legacy;
    Write(legacy, 1);
    Write(legacy, 2);
    MessageStream::WriteArray(legacy, Counts{31, 32});
    Write(legacy, 1);
    MessageStream::WriteArray(legacy, Counts{17, 12});
    legacy.put('!');
    legacy >> f.names;
    check(std::ranges::equal(values, Counts{17, 0, 0}) && legacy.get() == '!', "legacy vector and excess data consumed");
    std::stringstream short_array;
    Write(short_array, 3);
    Write(short_array, 4);
    MessageStream::WriteArray(short_array, Counts{1, 2});
    short_array >> f.names;
    check(std::ranges::equal(values, Counts{1, 2, 0, 0}), "short inner count and larger saved catalog");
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
    f.game.grants = &f.grants;
    f.game.InitializePlayerManager();
    auto& owner = *f.game.ManagerInitializePlayer(0, -1);
    init::PlayerStream stream{f.config};
    GameCore::Player::Instance::Formations groups(0);
    GameCore::Player::Bonuses bonuses{owner};
    init::PlayerRecords::Goodies goodies;
    init::PlayerRecords records{groups, goodies, bonuses};
    records.name_manager = &owner.EditNameManager();
    check(records.name_manager == &f.names && &owner.GetNameManager() == records.name_manager,
          "both accessors share the serialized manager");
    GameCore::Player::Instance detached;
    reject<std::logic_error>([&] { (void)detached.GetNameManager(); });
    reject<std::logic_error>([&] { (void)detached.EditNameManager(); });
    set_counts(f.names.EditUsageCounts(), {2, 7, 4});
    using Part = init::PlayerPart;
    std::stringstream wire;
    auto write = [](Part part, auto& out, const auto&) {
        check(part != Part::names, "delegated name writer");
        Write(out, part);
        return true;
    };
    stream.WritePlayer(wire, owner, records, write);
    f.names.EditUsageCounts().clear();
    stream.ReadPlayer(wire, owner, records, [](Part part, auto& in, auto&) {
        Part actual;
        MessageStream::Read(in, actual);
        return part == actual && part != Part::names;
    });
    check(std::ranges::equal(owner.GetNameManager().UsageCounts(), Counts{2, 7, 4}) && wire.peek() == EOF, "bound player names");
    auto& other = *f.grants.State(1).name_manager;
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
