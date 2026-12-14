#include "map/fixture.hpp"
#include "GameCore/Cache/Dispatcher.hpp"
#include "GameCore/Lua/ICity.hpp"
#include "GameCore/Lua/IDistrict.hpp"
#include "GameCore/Lua/IGame.hpp"
#include "GameCore/Lua/IMap.hpp"
#include "GameCore/Lua/IPlayer.hpp"
#include "GameCore/Lua/IPlayerManager.hpp"
#include "GameCore/Lua/IUnit.hpp"
#include "GameCore/Lua/ScriptMap.hpp"
#include "GameCore/Lua/Utility/functions.hpp"
#include "c6/cleanup_orders/cleanup_orders.hpp"
#include "c6/rivers.hpp"

extern "C" {
lua_State* luaL_newstate();
void lua_close(lua_State*);
void luaL_openlibs(lua_State*);
int luaL_loadstring(lua_State*, const char*);
int lua_pcall(lua_State*, int, int, int);
}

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

void exercise() {
    Fixture f;
    f.world.Initialize();
    f.game.InitializePlayerManager();
    f.game.AllocateInstance(0);
    py::Player view;
    f.yields.players.slots[0] = {0, &view};
    map_turn::RiverManager rivers{f.yields};
    world::Fallout fallout{f.map};
    visibility::Instance visibility;
    cleanup_orders::World manager{f.build, fallout, visibility};
    lua::ScriptMapBindings host{{f.world}, rivers};
    host.playerProperties = &manager;
    religion::PlayerReligion owner{0};
    found_city::Record city{{0, 65537}, owner};
    init::StartingUnit unit{0, 1, 7};
    py::DistrictState state{};
    DistrictWork district{state, 1};
    district.id = 19;
    f.yields.plots.at(1).owner = 0;
    std::unique_ptr<lua_State, decltype(&lua_close)> vm(luaL_newstate(), lua_close);
    auto* L = vm.get();
    check(L, "Lua state");
    luaL_openlibs(L);
    host.Bind(L);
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
                check(args->contains(0x23739f42) && data->kCity1.GetOwner() == 0 &&
                      data->kCity1.GetID() == 65537, "city component");
                break;
            case 0xbba42db5:
                check(args->contains(0xf0548bb7) && data->kUnit1.GetOwner() == 0 &&
                      data->kUnit1.GetID() == 7, "unit component");
                break;
            case 0x9ef8f3e7:
                check(args->contains(0xf343dc5a) && data->kDistrict1.GetOwner() == 0 &&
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
    lua::IUnit::Push(L, &unit);
    lua_setfield(L, lua::detail::globals, "unit");
    lua::IDistrict::Push(L, &district);
    lua_setfield(L, lua::detail::globals, "district");
    run(L, R"(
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
    auto key = init::MakeHash("test");
    check(changes == decltype(changes){{key, 3}, {key, 3}, {21, 3}, {21, 4}},
          "plot sends repeated updates, successful deletion and no rejected writes");
    const std::vector<unsigned> updates{key, key, 21, 21};
    for (auto hash : {0x30fbf8d2u, 0xbba42db5u, 0x9ef8f3e7u, 0x6195d70fu})
        check(reports[hash] == updates, "only updates and successful removals reported");
    auto other = init::MakeHash("other");
    check(reports[0x153e72c2] == std::vector<unsigned>{key, key, 21, 21, other, other},
          "player and manager report on the same channel");
    auto name = init::MakeHash("name");
    check(reports[0x4082a91e] == std::vector<unsigned>{8, 8, name, init::MakeHash("flags"), name,
          UINT32_MAX - 1, UINT32_MAX - 1, 9, 9}, "game reports");
    int expected = 0;
    for (auto* properties : {&city.GetDynamicProperties(), &unit.GetDynamicProperties(),
                             &district.GetDynamicProperties(), &f.game.GetPlayer(0)->GetDynamicProperties(),
                             &f.yields.plots.at(2).GetDynamicProperties()}) {
        check(properties->size() == 1 && properties->at(key).AsInt() == ++expected, "live owner");
    }
    check(f.game.GetDynamicProperties().at(init::MakeHash("flags")).type == 10 &&
          manager.defaults.empty() && !f.gameplay.calls && !f.map_rng.calls, "state and RNG");
}
} // namespace

int main() {
    try {
        exercise();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
