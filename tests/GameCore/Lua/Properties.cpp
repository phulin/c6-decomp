#include "Simulation/PlotYield/DistrictState.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/City/Districts/Production.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "GameCore/Lua/IFreeCities.hpp"
#include "GameCore/Lua/IGameConfiguration.hpp"
#include "GameCore/Lua/IMapConfiguration.hpp"
#include "GameCore/Lua/IPlayerConfiguration.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Lua/IWorldBuilderPlayerManager.hpp"
#include "GameCore/Map/StartPositioner.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/Map/Fixture.hpp"
#include "GameCore/Cache/Dispatcher.hpp"
#include "GameCore/Lua/ICity.hpp"
#include "GameCore/Lua/IDistrict.hpp"
#include "GameCore/Lua/IGame.hpp"
#include "GameCore/Lua/IMap.hpp"
#include "GameCore/Lua/IPlayer.hpp"
#include "GameCore/Lua/IPlayerManager.hpp"
#include "GameCore/Lua/IUnit.hpp"
#include "GameCore/Lua/ScriptMap.hpp"
#include "GameCore/Lua/Utility/Functions.hpp"
#include "GameCore/Player/CleanupOrders.hpp"
#include "GameCore/Map/River/Manager.hpp"

#include "Serialization/PropertyStream.hpp"

#include <limits>
#include <sstream>

extern "C" {
lua_State* luaL_newstate();
void lua_close(lua_State*);
void luaL_openlibs(lua_State*);
int luaL_loadstring(lua_State*, const char*);
int lua_pcall(lua_State*, int, int, int);
}

void checkLuaTable(lua_State*);

namespace {
namespace lua = GameCore::Lua;
namespace util = lua::Utility;

void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

void run(lua_State* L, const char* source) {
    if (luaL_loadstring(L, source) || lua_pcall(L, 0, 0, 0))
        throw std::runtime_error(lua_tolstring(L, -1, nullptr));
    check(lua_gettop(L) == 0, "stack balance");
}

void analogs() {
    using namespace ::Lua::Details;
    auto identity = []<class T>(T value) {
        check(&ToLuaAnalog<T>::Convert(value) == &value, "analog returns original argument");
    };
    identity("abc");
    identity(1);
    identity(1.25f);
    identity(true);
    identity(short(-2));
    identity(GameCore::PlayerTypes(1));
    identity(GameCore::EmergencyTypes(2));
    identity(GameCore::CivicTypes(3));
    identity(GameCore::TechTypes(4));
    identity(GameCore::ResolutionTypes(5));
    identity(GameCore::DiscussionTypes(6));
    identity(GameCore::DirectionTypes(7));
    unsigned bits = UINT32_MAX;
    check(&ToLuaAnalog<double>::Convert(bits) == &bits, "unsigned reference before widening");

    for (bool initial : {false, true}) {
        bool valid = initial;
        int i = -7;
        ArgValidator<int>::Validate(i, valid, nullptr);
        check(valid == initial && i == -7 && &FromLuaAnalog<int>::Convert(i) == &i, "int validator");
        const char* s = nullptr;
        ArgValidator<const char*>::Validate(s, valid, nullptr);
        check(valid == initial && !s && &FromLuaAnalog<const char*>::Convert(s) == &s, "null validator");
        double n = -2.75;
        ArgValidator<unsigned>::Validate(n, valid, nullptr);
        check(valid == initial && n == -2.75 && FromLuaAnalog<unsigned>::Convert(n) == UINT32_MAX - 1,
              "unsigned validator and conversion");
    }
}

void stackValues(lua_State* L) {
    using namespace ::Lua::Details;
    using Key = GameCore::Player::ComponentID;
    Push(L, "keep");
    Push(L, true);
    Push(L, false);
    Push(L, INT32_MIN);
    Push(L, 0.1f);
    Push(L, 0.1);
    Push(L, static_cast<const char*>(nullptr));
    Push(L, std::string("ab\0cd", 5));
    check(lua_gettop(L) == 8 && lua_type(L, 2) == 1 && lua_toboolean(L, 2) &&
          lua_type(L, 3) == 1 && !lua_toboolean(L, 3) &&
          lua_type(L, 4) == 3 && Get<int>(L, 4) == INT32_MIN &&
          Get<double>(L, 5) == double(0.1f) && Get<double>(L, 6) == 0.1 &&
          lua_type(L, 7) == lua::detail::nil && !Get<const char*>(L, 7) &&
          lua_type(L, 8) == 4 && std::string_view(Get<const char*>(L, 8)) == "ab", "scalar tags and values");
    check(Get<Key>(L, 7).GetBits() == 0xffffffff0000ffffULL &&
          Get<Simulation::PlotCoord>(L, 1) == Simulation::PlotCoord{0, 0}, "invalid table defaults");
    lua_settop(L, 1);

    constexpr double inf = std::numeric_limits<double>::infinity();
    struct Number { double input; int s; unsigned u; };
    for (Number n : {Number{2147483647.75, INT32_MAX, INT32_MAX},
                     Number{4294967295., -1, UINT32_MAX}, Number{4294967298.75, 2, 2},
                     Number{-2.75, -2, UINT32_MAX - 1}, Number{-2147483649., INT32_MIN, 0x80000000u},
                     Number{0x1p63, 0, 0}, Number{inf, 0, 0}, Number{-inf, INT32_MIN, 0x80000000u},
                     Number{std::numeric_limits<double>::quiet_NaN(), INT32_MIN, 0}}) {
        Push(L, n.input);
        check(Get<int>(L, -1) == n.s && DecodeU32(Get<double>(L, -1)) == n.u, "conversion widths");
        lua_settop(L, 1);
    }
    const Key key{GameCore::PlayerTypes(-3), 0xfedcba98, Key::CITY};
    Push(L, key);
    lua_getfield(L, -1, "id");
    check(lua_tonumber(L, -1) == -19088744, "signed component id");
    lua_settop(L, 2);
    check(Get<Key>(L, -1).GetBits() == key.GetBits(), "component round trip");
    Push(L, Simulation::PlotCoord{13, -5});
    check(Get<Simulation::PlotCoord>(L, -1) == Simulation::PlotCoord{13, -5}, "coordinate round trip");
    Push(L, "4294967295");
    lua_setfield(L, -2, "x");
    check(Get<Simulation::PlotCoord>(L, 3) == Simulation::PlotCoord{-1, -5} && lua_gettop(L) == 3 &&
          std::string_view(Get<const char*>(L, 1)) == "keep", "coordinate decode and stack balance");
    lua_settop(L, 0);
}

struct GameQueries : lua::IGameConfiguration {
    using IGameConfiguration::lIsHotseat;
    using IGameConfiguration::lIsLAN;
};

void configuration() {
    Fixture f{6, 3};
    f.world.Initialize();
    auto& config = f.game.config;
    using GameCore::Utilities::MakeHash;
    using namespace std::string_view_literals;

    check(!config.GetRuleSet() && !int(config.GetTurnTimerType()) && !config.IsLAN(),
          "missing game values");
    config.SetRuleSet("FIRST");
    check(config.GetRuleSet() == "FIRST"sv, "create game child");
    Data::TypedVariantMap root;
    auto child = [&](const char* name) -> Data::TypedVariantMap& {
        auto& value = root[MakeHash(name)];
        value.type = 10;
        value.entries = std::make_shared<Data::TypedVariantMap>();
        return *value.entries;
    };
    auto& game = child("GAME_ROOT");
    game[MakeHash("GAME_MODE")].Set(0x0138409au);
    game[MakeHash("GAME_MAX_TURNS")].Set(120);
    game[MakeHash("GAME_START_YEAR")].Set(-4000);
    game[MakeHash("GAME_START_ERA")].Set(33);
    game[MakeHash("GAME_SPEED_TYPE")].Set(0x138c84f1);
    game[MakeHash("RULESET")].Set("RULESET_EXPANSION_2");
    game[MakeHash("TURN_TIMER_TYPE")].Set(-1525060181);
    game[0].Set(19);
    auto& mapValues = child("MAP_ROOT");
    mapValues[MakeHash("MAP_SCRIPT")].Set("Île.lua");
    mapValues[MakeHash("IS_RANDOM_MAP_SCRIPT")].Set(true);
    mapValues[MakeHash("IS_RANDOM_MAP_SIZE")].Set(false);
    mapValues[9].Set(-7);
    auto& values = child("PLAYER_0");
    values[MakeHash("SLOT_STATUS")].Set(3);
    values[MakeHash("CIVILIZATION_LEVEL_TYPE_NAME")].Set("LEVEL_A");
    values[MakeHash("CIVILIZATION_LEVEL_TYPE_ID")].Set(41);
    values[MakeHash("CIVILIZATION_TYPE_ID")].Set(31);
    values[MakeHash("CIVILIZATION_TYPE_NAME")].Set("CIV_A");
    values[MakeHash("CIVILIZATION_DESCRIPTION")].Set("Civilization");
    values[MakeHash("CIVILIZATION_SHORT_DESCRIPTION")].Set("Civ");
    values[MakeHash("LEADER_NAME")].Set("Leader");
    values[MakeHash("LEADER_TYPE_NAME")].Set("LEADER_A");
    values[MakeHash("LEADER_TYPE_ID")].Set(29);
    values[MakeHash("NICK_NAME")].Set("Guest");
    values[MakeHash("HANDICAP_TYPE_ID")].Set(10);
    values[MakeHash("PLAYER_COLOR_TYPE")].Set(0xfffffffeu);
    values[MakeHash("STARTING_ERA_TYPE_NAME")].Set("ERA_A");
    child("PLAYER_1")[MakeHash("STARTING_ERA_TYPE_NAME")].Set(17);
    config = root;
    auto& slot = config.EditPlayers()[0];
    slot.position = {2, 1};
    check(&config.GetRootValues() == &config.EditRootValues() && config.IsLAN() &&
          int(config.GetGameMode()) == 0x0138409a && config.GetRuleSet() == "RULESET_EXPANSION_2"sv &&
          int(config.GetTurnTimerType()) == -1525060181, "loaded game options");
    check(slot.GetStartingEraTypeName(true) == "ERA_A"sv && slot.GetStartingEraTypeName(false) == "ERA_A"sv &&
          config.slots[1].GetStartingEraTypeName(true) == "DEFAULT"sv &&
          config.slots[2].GetStartingEraTypeName(true) == "UNDEFINED"sv &&
          !config.slots[2].GetStartingEraTypeName(false), "era name resolution");
    slot.SetStartingEraTypeName("uNdEfInEd");
    check(!slot.GetStartingEraTypeName(false) && slot.GetStartingEraTypeName(true) == "UNDEFINED"sv,
          "remove era");
    slot.SetStartingEraTypeName("ERA_B");
    check(slot.GetStartingEraTypeName(true) == "ERA_B"sv, "replace era");
    slot.SetStartingEraTypeName(nullptr);
    check(slot.GetStartingEraTypeName(true) == "DEFAULT"sv, "empty era");
    auto& map = config.EditMapConfiguration();
    char path[300] = "!";
    char16_t wide[260]{};
    check(!map.GetMapImportFilename(path, sizeof path) && path[0] == '!' &&
          map.GetScript(path, 4) && path == "Îl"sv && map.GetScript(wide, 260) && wide == u"Île.lua"sv &&
          map.IsRandomMapScript() && !map.IsRandomMapSize(), "loaded path and map options");
    map.SetMapImportFilename(u"北🌊.tmx");
    check(map.GetMapImportFilename(path, sizeof path) && path == "北🌊.tmx"sv, "UTF-16 import");
    const auto& starts = f.world.GetStartPositioner();
    const auto missing = GameCore::Map::StartPosInfo::None();
    check(missing.type == init::StartType::empty && missing.Index() == -1 &&
          starts.GetStartPosInfo(-1) == missing && int(starts.GetStartPosType(-1)) == 0 &&
          f.game.starts.positions.empty(), "absent start does not insert");
    f.game.starts.positions[8] = GameCore::Map::StartPosInfo::PlayerInfo(3);
    check(starts.GetStartPosInfo(8).Index() == 3 && int(starts.GetStartPosType(8)) == 1, "player start");
    f.game.starts.positions[9] = {init::StartType::leader, 7};
    f.game.starts.positions[10] = {init::StartType::civilization, 4};
    f.game.starts.positions[11] = GameCore::Map::StartPosInfo::RandomMajor();
    f.game.starts.positions[12] = GameCore::Map::StartPosInfo::RandomMinor();
    GameCore::Player::UnitID id;
    id.Set(GameCore::Player::ComponentID{GameCore::PlayerTypes(-3), 0xfedcba98u, GameCore::Player::ComponentID::GAME_GREATPEOPLE});
    id.Set(id);
    check(int(id.GetOwner()) == -3 && id.GetID() == 0xfedcba98u && id.GetType() == 1, "unit type preserved");

    GameCore::FreeCities::Instance city;
    city.index = 12;
    city.location = {2, 1};
    city.urban_defenses = 75;
    check(&city.GetLocation() == &city.location, "borrowed coordinates");
    GameCore::Map::River::Manager rivers{f.yields};
    lua::ScriptMapBindings host{{f.world}, rivers};
    std::unique_ptr<lua_State, decltype(&lua_close)> vm(luaL_newstate(), lua_close);
    auto* L = vm.get();
    check(L, "configuration Lua state");
    luaL_openlibs(L);
    host.Bind(L);
    lua::IGameConfiguration::Register(L);
    lua::IMapConfiguration::Register(L);
    lua::IPlayerConfiguration::Register(L);
    lua::IMap::Register(L);
    lua_createtable(L, 0, 2);
    lua::IWorldBuilderPlayerManager::PushMethods(L, -2);
    lua_setfield(L, lua::detail::globals, "starts");
    lua::IFreeCities::Push(L, &city);
    lua_setfield(L, lua::detail::globals, "city");
    check(lua::IGameConfiguration::GetInstance(L, 0) == &config &&
          lua::IMapConfiguration::GetInstance(L, 0) == &map &&
          GameQueries::lIsLAN(L) == 1 && lua_toboolean(L, -1) &&
          GameQueries::lIsHotseat(L) == 1 && !lua_toboolean(L, -1), "unregistered mode accessors");
    lua_settop(L, 0);
    lua_pushinteger(L, config.GetStartTurn());
    lua_setfield(L, lua::detail::globals, "startTurn");
    run(L, R"(
        local g, m, p = GameConfiguration, MapConfiguration, PlayerConfigurations[0]
        assert(g.GetValue(0) == 19 and g.GetValue("RULESET") == "RULESET_EXPANSION_2")
        assert(select("#",g.GetValue(false)) == 0 and select("#",g.GetValue("")) == 0)
        assert(g.GetStartTurn() == startTurn and g.GetStartYear() == -4000 and g.GetMaxTurns() == 120)
        assert(g.GetGameSpeedType() == 0x138c84f1 and g.GetStartEra() == 33)
        assert(g.IsNetworkMultiplayer() and g.IsAnyMultiplayer() and g.GetTurnTimerType() == -1525060181)
        assert(g.IsLAN == nil and g.IsHotseat == nil)
        assert(m.GetValue("MAP_SCRIPT") == "Île.lua" and m.GetValue("9") == -7)
        assert(select("#",m.GetValue("MISSING")) == 0 and select("#",m.GetValue({})) == 0)
        assert(p:GetColor() == -2 and p:GetCivilizationLevelTypeName() == "LEVEL_A")
        assert(p:GetCivilizationTypeID() == 31 and p:GetCivilizationTypeName() == "CIV_A")
        assert(p:GetCivilizationDescription() == "Civilization" and p:GetCivilizationShortDescription() == "Civ")
        assert(p:GetCivilizationLevelTypeID() == 41 and p:GetHandicapTypeID() == 10)
        assert(p:GetLeaderTypeID() == 29 and p:GetLeaderTypeName(true) == "LEADER_A" and p:GetLeaderName() == "Leader")
        assert(p:GetSlotStatus() == 3 and p:GetNickName() == "Guest" and p:GetPlayerName() == "Guest")
        assert(p:GetSlotName() == "Guest" and p:GetStartingPosition().x == 2 and p:GetStartingPosition().y == 1)
        assert(PlayerConfigurations[1]:GetColor() == 0 and PlayerConfigurations[1]:GetCivilizationLevelTypeName() == nil)
        assert(PlayerConfigurations[1]:GetLeaderTypeName(true) == "UNDEFINED")
        assert(city:GetIndex() == 12 and city:GetX() == 2 and city:GetY() == 1 and city:GetUrbanDefenses() == 75)
        assert(starts:GetStartPositionInfo() == nil and starts:GetStartPositionPlayer() == -1)
        assert(starts:GetStartPositionInfo(0) == nil and starts:GetStartPositionInfo(-1,1) == nil)
        assert(starts:GetStartPositionPlayer(2,1) == 3 and starts:GetStartPositionPlayer(9) == -1)
        local start = starts:GetStartPositionInfo(city:GetPlot())
        assert(start.Type == "Player" and start.Player == 3)
        assert(starts:GetStartPositionInfo(9).Leader == 7 and starts:GetStartPositionInfo(10).Civilization == 4)
        assert(starts:GetStartPositionInfo(11).Type == "RandomMajor")
        assert(starts:GetStartPositionInfo(12).Type == "RandomMinor")
        local c = city:GetLocation()
        assert(c.x == 2 and c.y == 1 and city:GetPlot() == Map.GetPlot(2,1))
    )");
    config.SetRuleSet(nullptr);
    slot.SetColor(41);
    city.location = {-9999, -9999};
    run(L, R"(
        assert(select("#",GameConfiguration.GetValue("RULESET")) == 0)
        assert(PlayerConfigurations[0]:GetColor() == 41 and select("#",city:GetPlot()) == 0)
    )");
    map.SetScript(u"北🌊.lua");
    check(!config.GetRuleSet() && map.GetScript(path, sizeof path) && path == "北🌊.lua"sv &&
          map.GetScript(wide, 260) && wide == u"北🌊.lua"sv, "live string updates");
}

void exercise() {
    Fixture f;
    f.world.Initialize();
    f.game.InitializePlayerManager();
    f.game.AllocateInstance(0);
    py::Player view;
    f.yields.players.slots[0] = {0, &view};
    GameCore::Map::River::Manager rivers{f.yields};
    GameCore::Game::Fallout::Manager fallout{f.map};
    GameCore::Map::Player::Visibility::Instance visibility;
    CleanupOrders::World manager{f.build, fallout, visibility};
    lua::ScriptMapBindings host{{f.world}, rivers};
    host.playerProperties = &manager;
    GameCore::Player::Religion owner{0};
    GameCore::City::Instance city{{0, 65537}, owner};
    GameCore::Unit::Instance unit{0, 1, 7};
    py::DistrictState state{};
    DistrictWork district{state, 1};
    district.id = 19;
    f.yields.plots.at(1).owner = 0;
    std::unique_ptr<lua_State, decltype(&lua_close)> vm(luaL_newstate(), lua_close);
    auto* L = vm.get();
    check(L, "Lua state");
    luaL_openlibs(L);
    host.Bind(L);
    checkLuaTable(L);
    stackValues(L);
    run(L, "GameCoreState = true");

    Data::TypedVariantMap props;
    using enum util::PropertyResult;
    unsigned out = 555;
    lua_pushstring(L, "");
    check(util::SetProperty(L, 1, props, &out) == MissingKey && out == 555, "empty name");
    lua_settop(L, 0);
    for (int i : {0, -1}) {
        lua_pushinteger(L, i);
        check(util::SetProperty(L, 1, props, &out) == InvalidKey && out == 555, "reserved key");
        lua_settop(L, 0);
    }
    props[0].Set(79);
    lua_pushboolean(L, 0);
    check(util::SetProperty(L, 1, props, &out) == InvalidKey && util::GetNumberOrHash(L, 1) == -1 &&
          util::GetProperty(L, 1, props) == 1 && lua_tointeger(L, -1) == 79, "key zero read");
    lua_settop(L, 0);
    lua_pushnumber(L, 4294967295.0);
    check(util::GetNumberOrHash(L, 1) == INT32_MIN, "native integer overflow");
    lua_settop(L, 0);
    lua_pushstring(L, "42");
    check(util::GetNumberOrHash(L, 1) == 42 && util::GetNumberOrHash(L, 2) == -1, "numeric key");
    check(util::SetProperty(L, 1, props, &out) == Success && out == 42, "absent deletion");
    lua_pushnumber(L, -2.25);
    check(util::SetProperty(L, 1, props, nullptr) == Updated && props.at(42).type == 4, "float");
    lua_settop(L, 1);
    check(util::SetProperty(L, 1, props, &out) == Removed && !props.contains(42), "missing value");
    lua_settop(L, 0);

    // Dispatcher handlers live until process shutdown. Store only copied
    // payload fields so that no callback borrows the test fixture.
    static std::map<unsigned, std::vector<unsigned>> reports;
    for (auto hash : {0x30fbf8d2u, 0xbba42db5u, 0x9ef8f3e7u, 0x153e72c2u, 0x6195d70fu, 0x4082a91eu}) {
        GameCore::Cache::Dispatcher::Register(hash, [](unsigned event, const GameCore::Events::EventData1* data,
                                                       const Data::TypedVariantMap* args) {
            check(data && args, "property report data");
            const auto& key = args->at(0xd6fcf3e4);
            check(key.type == (event == 0x153e72c2 ? 3 : 2), "reported property key signedness");
            switch (event) {
            case 0x30fbf8d2:
                check(args->contains(0x23739f42) && data->kCity1.GetOwner() == GameCore::PlayerTypes(0) &&
                      data->kCity1.GetID() == 65537, "city component");
                break;
            case 0xbba42db5:
                check(args->contains(0xf0548bb7) && data->kUnit1.GetOwner() == GameCore::PlayerTypes(0) &&
                      data->kUnit1.GetID() == 7, "unit component");
                break;
            case 0x9ef8f3e7:
                check(args->contains(0xf343dc5a) && data->kDistrict1.GetOwner() == GameCore::PlayerTypes(0) &&
                      data->kDistrict1.GetID() == 19, "district component");
                break;
            case 0x153e72c2: check(args->at(0xf06a2af2).AsInt() == 0, "player ID"); break;
            case 0x6195d70f: check(data->kLocation == PlotCoord{2, 0}, "report location"); break;
            }
            reports[event].push_back(key.AsUnsigned());
        }, {});
    }
    std::vector<std::pair<unsigned, int>> changes;
    auto disconnect = f.game.GetSignals().plot_property_changed.Subscribe(
        [&](PlotCoord plot, unsigned key, int change) {
            check(plot == PlotCoord{2, 0}, "property signal coordinate");
            check(f.yields.plots.at(2).GetDynamicProperties().contains(key) == (change == 3),
                  "property signal follows mutation");
            check(reports[0x6195d70f].size() == changes.size() + 1 &&
                  reports[0x6195d70f].back() == key, "plot report precedes the signal");
            changes.emplace_back(key, change);
        });
    lua::IGame::Register(L);
    check(lua::IGame::GetInstance(L, 0) == &f.game, "game instance");
    lua::IMap::Register(L);
    lua::IPlayer::Register(L);
    lua::IPlayerManager::Register(L);
    using enum Data::VariantValueType;
    const unsigned numbers[]{UINT32_MAX, 42};
    const unsigned char flags[]{0, 1};
    const float weights[]{-1.25f, 2.5f};
    const int points[]{2, -3, 4, 5};
    auto& values = unit.EditDynamicProperties();
    values.SetOwnedBuffer(101, dvt_UInt32, numbers, 4, 2);
    values.SetOwnedBuffer(102, dvt_Bool, flags, 1, 2);
    values.SetOwnedBuffer(103, dvt_Float, weights, 4, 2);
    values.SetOwnedBuffer(104, dvt_Coord2DInt32, points, 8, 1);
    values.SetOwnedBuffer(105, dvt_Coord2DInt32, points, 8, 2);
    lua::ICity::Push(L, &city);
    lua_setfield(L, lua::detail::globals, "city");
    unit.operations.location = {3, 1};
    lua::IUnit::Push(L, &unit);
    lua_setfield(L, lua::detail::globals, "unit");
    lua::IDistrict::Push(L, &district);
    lua_setfield(L, lua::detail::globals, "district");
    run(L, R"(
        local key = unit:GetComponentID()
        assert(key.player == 0 and key.type == 1 and key.id == 7)
        key.id = 99
        assert(unit:GetComponentID().id == 7 and select('#', unit:GetComponentID()) == 1)
        local pos = unit:GetLocation()
        assert(pos.x == 3 and pos.y == 1 and select('#', unit:GetLocation()) == 1)
        local list = unit:GetProperties()
        assert(list[101][1] == -1 and list[101][2] == 42)
        assert(list[102][1] == false and list[102][2] == true)
        assert(list[103][1] == -1.25 and list[103][2] == 2.5)
        assert(list[104].x == 2 and list[104].y == -3)
        assert(unit:GetProperty(105)[2].x == 4 and list[105][1].y == -3)
    )");
    values.clear();
    run(L, R"(
        local function count(...) return select('#',...) end
        assert(count(Game.GetProperty()) == 0 and count(Game.SetProperty(1)) == 0)
        assert(next(Game.GetProperties()) == nil)
        Game.SetProperty(8, "")
        assert(Game.GetProperty(8) == 0)
        Game.SetProperty(8, nil)
        Game.SetProperty("name", "99")
        assert(Game:GetProperty("name") == 99)
        Game:SetProperty("flags", {["7"]="42", [9]=false, nested={n=-12.5}, skip=print})
        local t = Game.GetProperty("flags")
        assert(t["7"] == "42" and t[9] == false and t.nested.n == -12.5 and t.skip == nil)
        t.nested.n = 0
        assert(Game.GetProperties().flags.nested.n == -12.5)
        Game.SetProperty("name", nil)
        assert(count(Game.GetProperty("name")) == 0)
        Game.SetProperty(-2.75, 2147483649)
        assert(Game.GetProperties()[-2] == 2147483648)
        Game.SetProperty(-2, nil)
        Game.SetProperty(9, print)
        assert(Game.GetProperty(9) == 0)
        Game.SetProperty(9, nil)
        local plot = Map.GetPlotByIndex(2)
        for i,obj in ipairs({city, unit, district, Players[0], plot}) do
            assert(count(obj:GetProperty("test")) == 0)
            assert(count(obj:SetProperty("test",i)) == 0 and obj:GetProperty("test") == i)
            obj:SetProperty("test",print)
            assert(obj:GetProperty("test") == i)
            obj:SetProperty("21", "hello")
            assert(obj:GetProperty(21) == "hello")
            obj:SetProperty(21)
            assert(count(obj:GetProperty("21")) == 0)
            obj:SetProperty(21, nil)
            assert(not pcall(obj.GetProperty, {}, "test"))
            assert(not pcall(obj.SetProperty, {}, "test", 9))
            obj:SetProperty(false, 3)
            obj:SetProperty("", 3)
        end
        assert(city:GetProperties().test == 1 and unit:GetProperties().test == 2)
        assert(count(Players[1]:GetProperty("test")) == 0)
        assert(count(Players[1]:SetProperty("test", 2)) == 0)
        local m = PlayerManager
        assert(count(m.GetDefaultProperty()) == 0 and count(m.GetProperty(0)) == 0)
        m.SetDefaultProperty(0, "default", {v=true})
        assert(m.GetDefaultProperty("default","v").v)
        assert(m.GetDefaultProperty("default","v",0) == true)
        assert(m.GetProperty(1,"default").v and count(m.GetProperty(0,"default")) == 0)
        assert(m.GetProperty(0,"default","v") == true)
        assert(m.GetProperty(Players[0],"test") == 4)
        assert(count(m.SetProperty(-1,"other",false)) == 0)
        m.SetProperty(0,"other", {v="5"})
        assert(m.GetProperty(0,"other","v") == "5")
        m.SetProperty(0,"other", 5, 9)
        assert(Players[0]:GetProperty("other").v == "5")
        m.SetProperty(Players[0],"other")
        m.SetDefaultProperty(0,"default")
        assert(count(m.GetProperty(0,"other")) == 0 and count(m.GetDefaultProperty("default")) == 0)
    )");
    disconnect();
    namespace wire = Simulation::MessageStream;
    std::stringstream saved;
    wire::WriteProperties(saved, f.game.GetDynamicProperties(), wire::PropertyKeys::names, wire::DefaultPropertyNames());
    f.game.EditDynamicProperties().clear();
    for (const auto* spelling : {"flags", "7", "nested", "n"})
        host.propertyNames.names.erase(GameCore::Utilities::MakeHash(spelling));
    wire::ReadProperties(saved, f.game.EditDynamicProperties(), wire::DefaultPropertyNames());
    run(L, R"(
        local t = Game.GetProperties().flags
        assert(t["7"] == "42" and t[9] == false and t.nested.n == -12.5)
        assert(Game:GetProperty("flags").nested.n == -12.5)
    )");
    auto key = GameCore::Utilities::MakeHash("test");
    check(changes == decltype(changes){{key, 3}, {key, 3}, {21, 3}, {21, 4}},
          "plot sends repeated updates, successful deletion and no rejected writes");
    const std::vector<unsigned> updates{key, key, 21, 21};
    for (auto hash : {0x30fbf8d2u, 0xbba42db5u, 0x9ef8f3e7u, 0x6195d70fu})
        check(reports[hash] == updates, "only updates and successful removals reported");
    auto other = GameCore::Utilities::MakeHash("other");
    check(reports[0x153e72c2] == std::vector<unsigned>{key, key, 21, 21, other, other},
          "player and manager report on the same channel");
    auto name = GameCore::Utilities::MakeHash("name");
    check(reports[0x4082a91e] == std::vector<unsigned>{8, 8, name, GameCore::Utilities::MakeHash("flags"), name,
          UINT32_MAX - 1, UINT32_MAX - 1, 9, 9}, "game reports");
    int expected = 0;
    for (auto* properties : {&city.GetDynamicProperties(), &unit.GetDynamicProperties(),
                             &district.GetDynamicProperties(), &f.game.GetPlayer(0)->GetDynamicProperties(),
                             &f.yields.plots.at(2).GetDynamicProperties()}) {
        check(properties->size() == 1 && properties->at(key).AsInt() == ++expected, "live owner");
    }
    check(f.game.GetDynamicProperties().at(GameCore::Utilities::MakeHash("flags")).type == 10 &&
          manager.defaults.empty() && !f.gameplay.calls && !f.map_rng.calls, "state and RNG");
}
} // namespace

int main() {
    try {
        analogs();
        configuration();
        exercise();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
