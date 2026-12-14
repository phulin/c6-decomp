#include "GameCore/Lua/Utility/functions.hpp"
#include "GameCore/Lua/IMapPlot.hpp"
#include "GameCore/Lua/ICity.hpp"
#include "c6/growth_effects/growth_effects.hpp"
#include "GameCore/Lua/ScriptMap.hpp"

namespace Lua::Details {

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
    out->SetPlayer(player);
    out->SetID(unsigned(id));
    out->SetType(type);
    return true;
}

} // namespace Lua::Details

namespace GameCore::Lua::Utility {

// Linux XP2 RVA 0x2ce7c30
bool GetPlotLocation(lua_State* L, c6::PlotCoord* out, int first, int trailing, int* next) {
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
    return c6::growth_effects::EditCity(ScriptMapBindings::Get(L).map.world.build, key);
}

} // namespace GameCore::Lua::Utility
