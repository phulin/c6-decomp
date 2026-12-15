#include "GameCore/Lua/Utility/Functions.hpp"
#include "GameCore/Lua/IMapPlot.hpp"
#include "GameCore/Lua/ICity.hpp"
#include "GameEffects/Effects/Growth.hpp"
#include "GameCore/Lua/ScriptMap.hpp"

namespace Lua::Details {
// Linux XP2 RVA 0x27a1990
template<> int Get<int>(lua_State* L, int index) {
    return DecodeS32(lua_tonumber(L, index));
}

// Linux XP2 RVA 0x2ce89d0
template<> double Get<double>(lua_State* L, int index) {
    return lua_tonumber(L, index);
}

// Linux XP2 RVA 0x2ce8aa0
template<> const char* Get<const char*>(lua_State* L, int index) {
    return lua_tolstring(L, index, nullptr);
}

// Linux XP2 RVA 0x2ce7760
template<> GameCore::Player::ComponentID Get<GameCore::Player::ComponentID>(lua_State* L, int index) {
    GameCore::Player::ComponentID key{}; // Native default at 0x1fe21f0.
    Get(L, &key, index);
    return key;
}

// Linux XP2 RVA 0x2ce74f0
template<> Simulation::PlotCoord Get<Simulation::PlotCoord>(lua_State* L, int index) {
    if (lua_type(L, index) != GameCore::Lua::detail::table)
        return Simulation::PlotCoord::FromXY(0, 0);
    auto field = [&](const char* name) {
        lua_getfield(L, index, name);
        const int result = Get<int>(L, -1);
        lua_settop(L, -2);
        return result;
    };
    const int x = field("x");
    return Simulation::PlotCoord::FromXY(x, field("y"));
}

// Linux XP2 RVA 0x2ce7790
bool Get(lua_State* L, GameCore::Player::ComponentID* out, int index) {
    if (lua_type(L, index) != GameCore::Lua::detail::table) return false;
    auto field = [&](const char* key) {
        lua_getfield(L, index, key);
        const int value = int(lua_tointeger(L, -1));
        lua_settop(L, -2);
        return value;
    };
    const int player = field("player");
    const int type = field("type");
    const int id = field("id");
    out->SetPlayer(GameCore::PlayerTypes(player));
    out->SetID(unsigned(id));
    out->SetType(GameCore::Player::ComponentID::Type(type));
    return true;
}

} // namespace Lua::Details

namespace GameCore::Lua::Utility {

// Linux XP2 RVA 0x2ce7c30
bool GetPlotLocation(lua_State* L, Simulation::PlotCoord* out, int first, int trailing, int* next) {
    const int count = lua_gettop(L) + 1 - first - trailing;
    if (next) *next = first;
    if (count <= 0) return false;
    auto& map = ScriptMapBindings::Get(L).map;
    // Pass only the plot arguments to the converted IMapPlot entry.
    int after = 1;
    bool ok = false;
    if (CheckScopedInstanceType(L, first, IMapPlot::GetTypeName())) {
        auto* view = IMapPlot::GetInstance(L, first);
        ok = map.GetPlotLocation({&view->plot}, *out, 1, 0, &after);
    } else if (count == 1) {
        ok = map.GetPlotLocation({int(lua_tointeger(L, first))}, *out, 1, 0, &after);
    } else if (count == 2) {
        ok = map.GetPlotLocation({int(lua_tointeger(L, first)), int(lua_tointeger(L, first + 1))},
                                 *out, 1, 0, &after);
    }
    if (next) *next = first + after - 1;
    return ok;
}

// Linux XP2 RVA 0x2ce8020
GameCore::City::Instance* GetCityInstance(lua_State* L, int index) {
    if (CheckScopedInstanceType(L, index, ICity::GetTypeName()))
        return ICity::GetInstance(L, index);
    GameCore::Player::ComponentID key{};
    if (!::Lua::Details::Get(L, &key, index) || !key.IsValid() || key.GetType() != 2)
        return nullptr;
    return Simulation::GrowthEffects::EditCity(ScriptMapBindings::Get(L).map.world.build, key);
}

} // namespace GameCore::Lua::Utility
