#include "c6/map_generation.hpp"
#include "c6/starting_grants.hpp"

#include <iostream>
#include <stdexcept>

namespace {
using namespace c6;
using namespace c6::initialization;
using Names = std::vector<std::string>;

void expect(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

struct Host : MapScripts, MapLua, Effects {
    Configuration config;
    Processor processor;
    Random gameplay, map_random;
    Map map{10, 6, true, false};
    Initializer game{config, processor, gameplay, map_random, *this, &map};
    MapFiles files;
    std::vector<initialization::Error> errors;
    Names events;
    std::string name;
    Id seed = 0;
    std::optional<Id> argument;
    Id results = -1;
    bool loaded = true, protected_call = true, called = true, table = true;
    Global global = Global::function;
    std::map<std::string_view, Global> globals;
    std::map<std::string_view, Id> integers;
    std::map<std::string_view, bool> booleans;
    std::map<std::string_view, std::vector<Entry>> entries;
    std::function<void()> on_call;

    Host() {
        config.eras = {{100, 0}};
        config.start_eras = {{100, -4000}};
        config.start_era = 100;
        config.sync_seed = 123;
        config.EditMapConfiguration().SetSeedInput(2);
        config.EditMapConfiguration().SetMapSize(Id(0xfedcba98));
        definitions = {{1, 44, 26}, {0xfedcba98, 10, 6}};
        config.EditMapConfiguration().SetScript("maps/test.LuA");
        game.map_files = &files;
        game.map_scripts = this;
    }

    MapLua& CreateLuaThread(std::string_view n, bool flag) override {
        expect(n == "Map Script" && !flag, "thread arguments");
        events.emplace_back("create");
        return *this;
    }
    bool LoadFile(MapLua& state, std::string_view path) override {
        expect(&state == this, "load thread");
        events.emplace_back(path);
        return loaded;
    }
    void FreeLuaThread(MapLua&) noexcept override { events.emplace_back("free"); }
    bool CallCFunction(MapLua& state, const std::function<bool()>& callback) override {
        expect(&state == this, "same map thread");
        events.emplace_back("protect");
        return protected_call && callback();
    }
    void LogSeed(std::string_view function, Id value) override {
        events.emplace_back(function);
        seed = value;
    }
    void Lock() override { events.emplace_back("lock"); }
    void Unlock() override { events.emplace_back("unlock"); }
    void CollectGarbage() override { events.emplace_back("collect"); }
    Global GetGlobal(std::string_view field) override {
        name = field;
        events.emplace_back(field);
        return globals.contains(field) ? globals.at(field) : global;
    }
    bool CallFunction(std::optional<Id> arg, Id count) override {
        argument = arg;
        results = count;
        events.emplace_back("call");
        if (on_call) on_call();
        return called;
    }
    void Error(LuaError error) override {
        events.emplace_back(error == LuaError::missing_entry ? "missing" : "failed");
    }
    bool IsTable() const override { return table; }
    std::optional<Id> Integer(std::string_view key) override {
        events.emplace_back(key);
        if (integers.contains(key)) return integers.at(key);
        return std::nullopt;
    }
    std::optional<bool> Boolean(std::string_view key) override {
        events.emplace_back(key);
        if (booleans.contains(key)) return booleans.at(key);
        return std::nullopt;
    }
    std::span<const Entry> Entries(std::string_view key) override {
        events.emplace_back(key);
        return entries[key];
    }

    void Run(Step step, Id, Id) override {
        if (step == Step::initialize_map) events.emplace_back("map");
        if (step == Step::map_generated) events.emplace_back("generated");
        if (step == Step::load_gameplay_scripts) events.emplace_back("scripts");
    }
    bool AIActive() const override { return false; }
    std::uint32_t ComponentCount() const override { return 0; }
    Id EngineLocalPlayer() const override { return -1; }
    Id HistoricalAgenda(Id) const override { return -1; }
    void SelectRandomAgendas(const RandomAgenda&, Id) override {}
    Script ResolveScriptPath() override { throw std::logic_error("legacy path"); }
    bool GenerateRandomMap() override { throw std::logic_error("legacy generator"); }
    bool AssignStartingPositions() override { throw std::logic_error("legacy assignment"); }
    void ReportError(initialization::Error error, Hash code) override {
        expect(code == 0x5c1317d7, "generation error code");
        errors.push_back(error);
    }
};

void test_typed_starts() {
    Host h;
    StartPositions positions{h.game};
    h.config.leaders = {{3000, 1}, {3010, 0}, {300, 2}};
    h.config.civilizations = {{3000, 0}, {3010, 1}};
    const StartPositions::Leader leader{3000};
    const StartPositions::Civilization civ{3000};
    expect(positions.Info(leader) == StartPosInfo{StartType::leader, 1} &&
           positions.Info(civ) == StartPosInfo{StartType::civilization, 0} &&
           positions.Info(StartPositions::Leader{none}) == StartPosInfo{StartType::leader, -1} &&
           positions.Info(StartPositions::Leader{300}).index == -1 &&
           positions.Info(StartPositions::Civilization{1}).index == 1, "resolve typed hashes or indices");
    expect(positions.RandomMajor() == StartPosInfo{StartType::random_major, -1} &&
           positions.RandomMinor() == StartPosInfo{StartType::random_minor, -1} &&
           positions.Info(StartType::empty) == StartPosInfo{StartType::empty, -1} &&
           positions.PlayerInfo(5) == StartPosInfo{StartType::player, 5}, "start tags");
    const auto& tree = positions.GetStartPositions();
    positions.SetStartPosition(5, leader);
    positions.SetStartPosition(8, civ);
    positions.SetStartPosition(12, 5);
    expect(&tree == &h.game.starts.positions && tree.size() == 3 &&
           h.config.slots[5].position == PlotCoord{2, 1}, "write through to player configuration");
    h.game.starts.positions[3] = positions.Info(leader);
    h.game.starts.positions[11] = positions.Info(civ);
    expect(positions.GetStartPositionCount(leader) == 2 && positions.GetStartPositionCount(civ) == 2 &&
           positions.GetStartPositionByIndex(0, leader) == 3 &&
           positions.GetStartPositionByIndex(1, leader) == 5 &&
           positions.GetStartPositionByIndex(-1, civ) == 8 &&
           positions.GetStartPositionByIndex(1, civ) == 11 &&
           positions.GetStartPositionByIndex(2, civ) == -1 && !h.gameplay.calls &&
           !h.map_random.calls, "typed queries preserve tree order without draws");
}

void test_lifetime() {
    Host h;
    {
        Generator generator(h.game, "a.lua");
        expect(generator.IsValid() && h.events == Names{"create", "a.lua"}, "loaded map state");
    }
    expect(h.events.back() == "free", "release after generator lifetime");
    h.events.clear();
    h.loaded = false;
    {
        Generator generator(h.game, "bad.lua");
        MapParameters data(8, 9, 0, 0, false, false, 42);
        InitialItemsOverrides overrides;
        expect(!generator.IsValid() && !generator.GetMapInitData(data, 0) &&
               data.width == 8 && data.size == 42 && !generator.GenerateRandomMap() &&
               !generator.AssignStartingPositions() && !generator.GetGameInitialItemsOverrides(overrides),
               "failed load leaves an inert generator");
        expect(h.events.back() == "free", "failed load frees immediately");
    }
    expect(h.events == Names{"create", "bad.lua", "free"}, "failed load freed only once");
}

void test_map_random() {
    Host h;
    auto& random = Generator::GetRandom(h.game);
    random.Initialize(2);
    expect(&random == &h.map_random && &random != &h.gameplay, "generator stream identity");
    expect(!Generator::GetRandomNumber(h.game, {}, "map") &&
           !Generator::GetRandomNumber(h.game, 3, {}) && !random.calls, "bad Lua arguments");
    expect(Generator::GetRandomNumber(h.game, 65539, "") == 1 &&
           random.seed == 2207042835u && random.calls == 1 && !h.gameplay.calls,
           "narrow bound on map stream");
    expect(Generator::GetRandomNumber(h.game, 65536, "zero") == 0 && random.calls == 2,
           "zero bound consumes a draw");
}

void test_catalog() {
    Host host;
    host.definitions.clear();
    expect(!host.size() && !host.GetCount() && !host.At(0) && !host.Find("MAP_TEST"),
           "empty map catalog");
    host.definitions = {{MakeHash("MAP_FIRST"), 10, 4}, {MakeHash("MAP_TEST"), 20, 8}};
    expect(host.size() == 2 && host.GetCount() == 2 && host.At(0) == &host.definitions.front() &&
           host.At(1) == &host.definitions.back() && !host.At(2) && !host.At(UINT32_MAX),
           "unsigned map definition bounds");
    expect(host.Find("MAP_TEST") == host.At(1) && !host.Find("MAP_ABSENT") &&
           !host.gameplay.calls && !host.map_random.calls, "hashed name resolves the live row");
}

void test_map_data() {
    Host h;
    Generator generator(h.game, "m.lua");
    expect(h.FindMap(1) == 1 && h.FindMap(0xfedcba98) == 1 && h.FindMap(none) == -1,
           "index precedes matching hash");
    MapParameters data(1, 2, 90, -90, true, false, none);
    h.integers = {{"Width", 0}, {"TopLatitude", 55}, {"BottomLatitude", -13}};
    h.booleans = {{"WrapX", false}, {"WrapY", true}};
    h.events.clear();
    h.called = false;
    expect(Generator::pGetMapInitData(h, h, data, 1) && h.results == 1 &&
           h.argument == static_cast<Id>(0xfedcba98) && data.width == 0 && data.height == 2 &&
           !data.wrap_x && data.wrap_y && data.top_latitude == 55 && data.bottom_latitude == -13 &&
           data.size == none, "Lua table controls optional data and preserves omitted fields");
    expect(h.events == Names{"GetMapInitData", "call", "Width", "Height", "WrapX", "WrapY",
                             "TopLatitude", "BottomLatitude"}, "read fields in native order");
    h.table = false;
    expect(!generator.GetMapInitData(data, 0xfedcba98) && data.width == 10 && data.height == 6 &&
           data.size == 1 && data.wrap_y, "non-table leaves defaults");
    h.table = true;
    h.integers = {{"Height", -4}};
    expect(generator.GetMapInitData(data, 0) && data.width == 44 && data.height == -4 &&
           data.size == 0 && h.argument == 1, "indexed map defaults precede script");
    h.global = Global::other;
    expect(!generator.GetMapInitData(data, 999) && data.width == 64 && data.height == 32 &&
           data.size == none && h.events.back() == "GetMapInitData", "missing map and optional function");
    h.global = Global::function;
    bool rejected = false;
    try {
        generator.GetMapInitData(data, 999);
    } catch (const std::logic_error&) {
        rejected = true;
    }
    expect(rejected, "invalid definition cannot supply a type hash");
    h.protected_call = false;
    expect(!generator.GetMapInitData(data, 0) && data.width == 44 && data.height == 26,
           "failed protected call keeps definition defaults");
}

void test_required_calls() {
    Host h;
    Generator generator(h.game, "m.lua");
    h.map_random.Initialize(none);
    for (bool assign : {false, true}) {
        const auto direct = assign ? Generator::pSetDefaultAssignedStartingPlots : Generator::pGenerateRandomMap;
        const auto entry = assign ? "SetDefaultAssignedStartingPlots" : "GenerateMap";
        const auto log = assign ? "SetDefaultAssignedStartingPlots" : "GenerateRandomMap";
        const auto run = [&] { return assign ? generator.AssignStartingPositions() : generator.GenerateRandomMap(); };
        h.global = Global::nil;
        h.events.clear();
        expect(!direct(h) && h.events == Names{entry, "missing"}, "missing required Lua global");
        h.global = Global::other;
        h.called = false;
        h.events.clear();
        expect(!direct(h) && h.events == Names{entry, "call", "failed"}, "non-nil attempted");
        h.global = Global::function;
        h.called = true;
        expect(direct(h) && !h.argument && h.results == 0, "no Lua arguments or results");
        h.events.clear();
        h.protected_call = true;
        expect(run() && h.events == Names{log, "protect", entry, "call", "lock", "collect", "unlock"}
               && h.seed == -1 && !h.map_random.calls, "seed observation and collection");
        h.events.clear();
        h.protected_call = false;
        expect(!run() && h.events == Names{log, "protect", "lock", "collect", "unlock"},
               "collection after protected failure");
        h.events.clear();
        h.game.map_scripts = nullptr;
        expect(!run() && h.events.empty(), "absent script system");
        h.game.map_scripts = &h;
    }
}

void test_overrides() {
    Host h;
    Generator generator(h.game, "m.lua");
    InitialItemsOverrides data;
    data.free_techs[1] = true;
    data.units[63] = true;
    h.entries["GrantInitialFreeTechsPerPlayer"] =
        {{0, true}, {1, false}, {-1, true}, {64, true}, {2, {}}, {{}, true}, {3, true}, {3, false}};
    h.entries["GrantInitialGoldPerPlayer"] = {{63, true}};
    h.entries["GrantInitialCulturePerPlayer"] = {{2, true}};
    h.entries["ClearResearchQueuePerPlayer"] = {{3, true}};
    h.entries["GrantInitialUnitsPerPlayer"] = {{4, true}};
    h.events.clear();
    expect(Generator::pGetGameInitialItemsOverrides(h, data) && !h.argument && h.results == 1 &&
           data.free_techs[0] && !data.free_techs[1] && !data.free_techs[2] && !data.free_techs[3] &&
           data.gold[63] && data.culture[2] && data.clear_research_queue[3] &&
           data.units[4] && data.units[63], "per-player override filters and ranges");
    expect(h.events == Names{"GetGameInitialItemsOverrides", "call", "GrantInitialFreeTechsPerPlayer",
           "GrantInitialGoldPerPlayer", "GrantInitialCulturePerPlayer", "ClearResearchQueuePerPlayer",
           "GrantInitialUnitsPerPlayer"}, "override field order");
    h.entries.clear();
    expect(generator.GetGameInitialItemsOverrides(data) && data.units[4], "empty table success");
    h.table = false;
    expect(!generator.GetGameInitialItemsOverrides(data), "non-table rejected");
    h.global = Global::other;
    expect(!generator.GetGameInitialItemsOverrides(data) && h.events.back() == "GetGameInitialItemsOverrides",
           "non-function skipped");
}

void test_script_assignment() {
    Host h;
    h.config.slots[0] = Slot{3, 201, 301, major};
    h.game.InitializePlayerManager();
    h.game.InitializePlayers();
    h.map_random.Initialize(99);
    h.on_call = [&] { h.game.SetLocation(0, {1, 0}); };
    h.called = false;
    expect(!h.game.InitializePlayersFromStartPositions(true) && h.seed == 99 &&
           h.events == Names{"create", "SetDefaultAssignedStartingPlots.lua",
               "SetDefaultAssignedStartingPlots", "protect", "SetDefaultAssignedStartingPlots",
               "call", "failed", "lock", "collect", "unlock", "free"} &&
           h.game.players[0].location == PlotCoord{1, 0} && !h.map_random.calls && !h.map_random.resets,
           "assignment failure preserves the location and skips seed reset");
}

void test_script_order() {
    Host h;
    h.config.slots[0] = Slot{3, 201, 301, major};
    h.map_random.Initialize(10);
    h.table = false;
    h.on_call = [&] {
        if (h.name == "GetMapInitData") {
            expect(h.map_random.seed == 10, "initial call before reset");
        } else {
            expect(h.name == "GenerateMap" && h.seed == 2 && h.game.visibility_disabled &&
                   h.map_random.calls == 1 && h.game.parameters->width == 10, "reset before generation");
            h.game.SetLocation(0, {5, 1});
        }
        Generator::GetRandomNumber(h.game, 6, "test");
    };
    expect(h.game.InitializeNewGame() && h.events == Names{"create", "maps/test.LuA", "protect",
           "GetMapInitData", "call", "map", "GenerateRandomMap", "protect", "GenerateMap", "call",
           "lock", "collect", "unlock", "generated", "free", "scripts"} &&
           h.map_random.calls == 2 && h.map_random.resets == 1 && h.map_random.seed == 2207042835u &&
           !h.gameplay.calls && !h.game.visibility_disabled, "map thread and RNG across setup");
    // Archived base30-v6 events 990-994 show both native callbacks on
    // one thread and only GenerateMap entering the VM as a Lua function.
    Host recorded;
    recorded.globals["GetMapInitData"] = Global::nil;
    expect(recorded.game.InitializeNewGame() && recorded.events == Names{"create", "maps/test.LuA",
           "protect", "GetMapInitData", "map", "GenerateRandomMap", "protect", "GenerateMap",
           "call", "lock", "collect", "unlock", "generated", "free", "scripts"} &&
           !recorded.argument && recorded.results == 0, "archived map callback order");
    Host failed;
    failed.loaded = false;
    expect(!failed.game.InitializeNewGame() && failed.events == Names{"create", "maps/test.LuA", "free", "map"}
           && failed.errors == std::vector{Error::generate_map} && failed.map_random.seed == 2,
           "failed load still resets and initializes map");
}

} // namespace

int main() {
    try {
        test_typed_starts();
        test_lifetime();
        test_map_random();
        test_catalog();
        test_map_data();
        test_required_calls();
        test_overrides();
        test_script_assignment();
        test_script_order();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map>
// XP2 test 0x2246eb0
void test_0x2246eb0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2246eb0";
}
// XP2 test 0x2248ab0
void test_0x2248ab0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2248ab0";
}
// XP2 test 0x22a2660
void test_0x22a2660() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22a2660";
}
// XP2 test 0x22e40c0
void test_0x22e40c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22e40c0";
}
// XP2 test 0x22e4110
void test_0x22e4110() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22e4110";
}
// XP2 test 0x2299890
void test_0x2299890() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2299890";
}
// XP2 test 0x22998a0
void test_0x22998a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22998a0";
}
// XP2 test 0x2299c90
void test_0x2299c90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2299c90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::StartPosInfo
// XP2 test 0x2d14250
void test_0x2d14250() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d14250";
}
// XP2 test 0x2d134e0
void test_0x2d134e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d134e0";
}
#endif // XP2 scaffold
