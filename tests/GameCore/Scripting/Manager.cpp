#include "GameCore/Game/Eras.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "Simulation/Components/Context.hpp"
#include "Simulation/Components/Game.hpp"
#include "GameCore/Scripting/Manager.hpp"
#include "GameCore/Exports/ScriptSystemUtility.hpp"
#include "GameCore/Lua/ScriptMap.hpp"
#include "GameCore/Map/Fixture.hpp"
#include "GameCore/Map/River/Manager.hpp"
#include "DefinitionContext.hpp"
#include "ScriptHost.hpp"

#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <map>
#include <regex>
#include <string>
#include <vector>

extern "C" {
lua_State* luaL_newstate();
void luaL_openlibs(lua_State*);
void lua_close(lua_State*);
int luaL_loadstring(lua_State*, const char*);
int lua_pcall(lua_State*, int, int, int);
}

namespace {
using GameCore::Scripting::Manager;

static_assert(sizeof(Manager) == 0x30);
static_assert(sizeof(Manager::StateEntry) == 0x428);

void check(bool result, const char* message) {
    if (!result) throw std::runtime_error(message);
}

struct Scripts : Simulation::Test::ScriptHost {
    GameCore::Lua::ScriptMapBindings& bindings;
    GameCore::Exports::ScriptSystemUtility utility;
    explicit Scripts(GameCore::Lua::ScriptMapBindings& host) : bindings(host) {}
    std::vector<std::wstring> paths;
    std::map<std::wstring, std::string> sources;
    std::map<lua_State*, std::string> states;
    std::vector<std::string> events;
    bool redirect = true;

    unsigned int GetGameplayScriptCount() override { ++queries; return paths.size(); }
    const wchar_t* GetGameplayScript(unsigned int i) override { return paths.at(i).c_str(); }
    bool FileExists(const wchar_t* path, bool allow) override {
        check(allow == redirect, "redirection flag");
        events.emplace_back(sources.contains(path) ? "exists" : "missing");
        return sources.contains(path);
    }
    lua_State* CreateLuaThread(const char* title, bool flag) override {
        check(!flag, "thread flag");
        auto* L = luaL_newstate();
        check(L && states.emplace(L, title).second, "fresh VM");
        luaL_openlibs(L);
        bindings.Bind(L);
        lua_pushboolean(L, 1);
        lua_setfield(L, GameCore::Lua::detail::globals, "GameCoreState");
        GameCore::Interfaces::IScriptSystemUtility1& api = utility;
        api.RegisterScriptLibraries(L);
        events.push_back("create " + states.at(L));
        return L;
    }
    bool LoadFile(lua_State* L, const wchar_t* path) override {
        events.push_back("load " + states.at(L));
        return !luaL_loadstring(L, sources.at(path).c_str()) && !lua_pcall(L, 0, 0, 0);
    }
    void ExposeStateToTuner(lua_State* L) override {
        events.push_back("expose " + states.at(L));
        check(lua_gettop(L) == 0, "stack after file");
    }
    void FreeLuaThread(lua_State* L) override {
        events.push_back("free " + states.at(L));
        lua_close(L);
        states.erase(L);
    }
};

void lifetime() {
    Manager empty;
    check(empty.LoadGameplayScripts(), "null script service");
    Fixture f;
    f.world.Initialize();
    GameCore::Map::River::Manager rivers{f.yields};
    GameCore::Lua::ScriptMapBindings bindings{{f.world}, rivers};
    Scripts scripts(bindings);
    {
        Manager manager;
        check(manager.LoadGameplayScripts() && scripts.queries == 1, "empty inventory");
        check(!manager.LoadState(nullptr, true, true) && !manager.LoadState(L"", true, true), "invalid paths");
        manager.UnloadState(nullptr);
        manager.UnloadState(L"");
        scripts.paths = {L"a/One.v2.lua", L"Bad.lua", L"Absent.lua", L"Two.lua", L"b\\ONE.V2.lua"};
        scripts.sources = {{scripts.paths[0], "assert(type(Game.GetEras) == 'function' and YieldTypes.FAITH == 5)"},
                           {scripts.paths[1], "error('load failure')"},
                           {scripts.paths[3], "assert(type(Game.GetEras) == 'function' and YieldTypes.FAITH == 5)"},
                           {scripts.paths[4], "assert(type(Game.GetEras) == 'function' and YieldTypes.FAITH == 5)"}};
        check(!manager.LoadGameplayScripts() && scripts.queries == 2 && scripts.states.size() == 2,
              "sample count once and keep later successes");
        check(scripts.events == std::vector<std::string>{
            "exists", "create One.v2", "load One.v2", "expose One.v2",
            "exists", "create Bad", "load Bad", "free Bad", "missing",
            "exists", "create Two", "load Two", "expose Two",
            "free One.v2", "exists", "create ONE.V2", "load ONE.V2", "expose ONE.V2"},
            "ordered replacement, protected failure and publication");
        scripts.events.clear();
        manager.StartupGame();
        manager.UnloadState(L"no-match.lua");
        manager.ShutdownGame();
        manager.ShutdownGame();
        check(scripts.events == std::vector<std::string>{"free Two", "free ONE.V2"} && scripts.states.empty(),
              "free once in logical order after hole reuse");
        scripts.redirect = false;
        check(manager.LoadState(L"Two.lua", false, false), "companion flags");
        scripts.events.clear();
        check(!manager.LoadState(L"new/tWO.mod", false, false) &&
              scripts.events == std::vector<std::string>{"free Two", "missing"},
              "failed replacement evicts first");
        scripts.sources[L"München.lua"] = "return true";
        check(manager.LoadState(L"München.lua", false, false) && manager.Initialize() &&
              scripts.events.back() == "free München", "UTF-8 title and initialize reset");
        check(manager.LoadState(L"Two.lua", false, false), "final state");
    }
    check(scripts.states.empty() && scripts.events.back() == "free Two", "destructor release");
}

void nullThread() {
    struct Host : Simulation::Test::ScriptHost {
        bool result = false;
        unsigned loads = 0, frees = 0;
        bool FileExists(const wchar_t*, bool) override { return true; }
        lua_State* CreateLuaThread(const char*, bool) override { return nullptr; }
        bool LoadFile(lua_State* L, const wchar_t*) override {
            check(!L, "forward null thread");
            ++loads;
            return result;
        }
        void FreeLuaThread(lua_State* L) override {
            check(!L, "release failed null thread");
            ++frees;
        }
    } host;
    Manager manager;
    check(!manager.LoadGameplayScripts() && host.loads == 1 && host.frees == 1, "failed null load");
    host.result = true;
    check(manager.LoadGameplayScripts() && host.loads == 2, "successful null load");
    manager.ShutdownGame();
    check(host.frees == 1, "null state never retained");
}

// Test-only translation for the typed local declarations in this one HKS asset.
std::string worldCongress(const std::filesystem::path& root) {
    std::ifstream file(root / "DLC/expansion2/scripts/worldcongress.lua");
    check(file.good(), "open Expansion2Scripts WorldCongress");
    std::string source(std::istreambuf_iterator<char>{file}, {});
    const std::regex annotation(R"((local\s+\w+)\s*:\s*(boolean|number|object|table)\b)");
    return std::regex_replace(source, annotation, "$1");
}

void restore(const char* assets) {
    Fixture f;
    f.world.Initialize();
    GameCore::Map::River::Manager rivers{f.yields};
    GameCore::Lua::ScriptMapBindings bindings{{f.world}, rivers};
    Scripts scripts(bindings);
    Simulation::Test::DefinitionContext owner(f.game);
    auto& context = owner.context;
    owner.stream.run = [](Simulation::Initialization::RestoreStep) {};
    check(&Manager::GetInstance() == &context.GetScripting(), "context owns script manager");
    scripts.paths = {L"Scripts/Grid.lua"};
    scripts.sources[scripts.paths[0]] = R"(
        local w, h = Map.GetGridSize()
        assert(w == 5 and h == 4 and GameDefines.MAX_PLAYERS == 64)
        result = w * h
    )";
    context.InitializeExistingGame();
    check(scripts.states.size() == 1, "startup retained live gameplay state");
    auto* grid = scripts.states.begin()->first;
    lua_getfield(grid, GameCore::Lua::detail::globals, "result");
    check(lua_tointeger(grid, -1) == 20, "gameplay module ran against bound map");
    lua_settop(grid, 0);
    Score::Eras scores;
    Components::Context parent;
    Components::Game registry{parent, {}};
    if (assets) {
        f.game.components = &registry;
        registry.great_people_index = registry.GetComponentCount();
        registry.AddComponent(GameCore::Game::GreatPeople::CreateComponent(), "GreatPeople");
        auto& people = *GameCore::Game::GreatPeople::Edit(registry);
        registry.eras_index = registry.GetComponentCount();
        registry.AddComponent(std::make_unique<GameCore::Game::Eras>(f.game, people, f.techs, f.culture, scores), "GameEras");
        auto& eras = *GameCore::Game::Eras::Edit(registry);
        people.present = {{0,-1,7,1}, {1,-1,-1,1}};
        eras.SetCurrentEra(1, 0);
        const auto draws = f.gameplay.calls;
        scripts.paths = {L"Scripts/WorldCongress.lua"};
        // Supply the app's GameEvents.Add surface and a small rules fixture.
        scripts.sources[scripts.paths[0]] = R"(
            local callbacks, count = {}, 0
            GameEvents = setmetatable({}, {__index = function(_, key)
                return {Add = function(fn)
                    assert(type(fn) == 'function' and not callbacks[key])
                    callbacks[key], count = fn, count + 1
                end}
            end})
        )" + worldCongress(assets) + R"(
            assert(count == 20 and callbacks.WC_Validate_MILITARY_ADVISORY)
            GameInfo = { Resolutions = {} }
            local args = { Resolutions = {94, 22} }
            local before = args.Resolutions
            callbacks.CanUseResolutions(args)
            assert(before ~= args.Resolutions and #args.Resolutions == 2
                   and args.Resolutions[1] == 94 and args.Resolutions[2] == 22)
            local function rows(data)
                local lookup = {}
                for _, row in ipairs(data) do lookup[row.Hash] = row end
                return setmetatable(lookup, {__call = function()
                    local i = 0
                    return function() i = i + 1; return data[i] end
                end})
            end
            GameInfo.Eras = {[1]={ChronologyIndex=0}, [0]={ChronologyIndex=1}}
            GameInfo.Civics = {LATE={EraType=0}}
            GameInfo.Technologies = {EARLY={EraType=1}}
            GameInfo.Districts = rows{
                {Hash=81, DistrictType='DISTRICT_HOLY_SITE', PrereqCivic='LATE'},
                {Hash=42, DistrictType='DISTRICT_CAMPUS', PrereqTech='EARLY'}
            }
            GameInfo.GreatPersonClasses = rows{{Index=1, Hash=91}, {Index=0, Hash=72}}
            function validate(districts, classes)
                local options = {}
                callbacks.WC_Validate_UrbanDevelopment(0, 0, options)
                assert(table.concat(options.ResolutionOptions, ',') == districts)
                options = {}
                callbacks.WC_Validate_Patronage(0, 0, options)
                assert(table.concat(options.ResolutionOptions, ',') == classes)
            end
            validate('42', '72')
        )";
        check(context.GetScripting().LoadGameplayScripts() && scripts.states.size() == 2,
              "stock Expansion2Scripts callback registration and dispatch");
        eras.SetCurrentEra(0, 10);
        people.present[0].individual = -1;
        people.present[1].individual = 8;
        auto* L = scripts.states.begin()->first;
        if (L == grid) L = scripts.states.rbegin()->first;
        check(!luaL_loadstring(grid, "assert(validate == nil and result == 20)") &&
              !lua_pcall(grid, 0, 0, 0), "Congress globals are isolated from the grid state");
        check(!luaL_loadstring(L, "validate('81,42', '91')") && !lua_pcall(L, 0, 0, 0) &&
              lua_gettop(L) == 0 && f.gameplay.calls == draws, "stock validators reread live managers without draws");
    }
    context.ShutdownGame();
    f.game.components = nullptr;
    check(scripts.states.empty(), "context shutdown frees gameplay VMs");
}
} // namespace

int main() {
    Path::FixedBuffer source, assigned;
    check(!*source.c_str(), "default path is empty");
    source.assign(L"scripts/α.lua");
    const Path::FixedBuffer copied(source);
    check(&(assigned = copied) == &assigned, "path assignment returns destination");
    source.assign(L"new");
    assigned = assigned;
    check(std::wstring_view(copied.c_str()) == L"scripts/α.lua" &&
          std::wstring_view(assigned.c_str()) == copied.c_str() &&
          assigned.c_str() != copied.c_str() && copied.c_str() != source.c_str(), "independent path storage");
    lifetime();
    nullThread();
    restore(std::getenv("C6_ASSETS_DIR"));
}
