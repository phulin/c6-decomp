#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_ITradeManager.parts/TradeArguments.inl"
#include "Civ6/Src/GameCore/Core/Lua/Lua_IMapPlot.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IPlayerTechs.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IGameReligion.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

#include <cstring>
#include <dlfcn.h>
#include <stdexcept>

namespace {
void check(bool ok, const char* reason) {
    if (!ok) throw std::runtime_error(reason);
}

// Translate XP2's 32-bit Lua integers to the LuaJIT 5.1 ABI.
void* library = dlopen("libluajit-5.1.so.2", RTLD_NOW);

template<class Function>
Function symbol(const char* name) {
    check(library != nullptr, "LuaJIT runtime");
    auto fn = reinterpret_cast<Function>(dlsym(library, name));
    check(fn != nullptr, name);
    return fn;
}
}

int lua_gettop(lua_State* L) { return symbol<decltype(&lua_gettop)>("lua_gettop")(L); }
lua_Integer lua_tointeger(lua_State* L, int i) {
    return static_cast<lua_Integer>(symbol<std::ptrdiff_t (*)(lua_State*, int)>("lua_tointeger")(L, i));
}
void lua_pushinteger(lua_State* L, lua_Integer i) {
    symbol<void (*)(lua_State*, std::ptrdiff_t)>("lua_pushinteger")(L, i);
}
void lua_createtable(lua_State* L, int n, int m) {
    symbol<decltype(&lua_createtable)>("lua_createtable")(L, n, m);
}
void lua_pushstring(lua_State* L, const char* s) {
    symbol<decltype(&lua_pushstring)>("lua_pushstring")(L, s);
}
void lua_setfield(lua_State* L, int i, const char* key) {
    symbol<decltype(&lua_setfield)>("lua_setfield")(L, i, key);
}
void lua_rawseti(lua_State* L, int i, int n) {
    symbol<decltype(&lua_rawseti)>("lua_rawseti")(L, i, n);
}
void lua_rawgeti(lua_State* L, int i, int n) {
    symbol<decltype(&lua_rawgeti)>("lua_rawgeti")(L, i, n);
}
void lua_pushvalue(lua_State* L, int i) { symbol<decltype(&lua_pushvalue)>("lua_pushvalue")(L, i); }
void lua_pushnil(lua_State* L) { symbol<decltype(&lua_pushnil)>("lua_pushnil")(L); }
void lua_settop(lua_State* L, int n) { symbol<decltype(&lua_settop)>("lua_settop")(L, n); }
int lua_type(lua_State* L, int i) { return symbol<decltype(&lua_type)>("lua_type")(L, i); }
void lua_getfield(lua_State* L, int i, const char* key) {
    symbol<decltype(&lua_getfield)>("lua_getfield")(L, i, key);
}
int lua_isstring(lua_State* L, int i) { return symbol<decltype(&lua_isstring)>("lua_isstring")(L, i); }
const char* lua_tostring(lua_State* L, int i) {
    return symbol<const char* (*)(lua_State*, int, std::size_t*)>("lua_tolstring")(L, i, nullptr);
}
void* lua_touserdata(lua_State* L, int i) {
    return symbol<decltype(&lua_touserdata)>("lua_touserdata")(L, i);
}
void lua_pop(lua_State* L, int n) { lua_settop(L, -n - 1); }
int luaL_error(lua_State* L, const char* message, ...) {
    return symbol<decltype(&luaL_error)>("luaL_error")(L, "%s", message);
}
int Platform::strcmp(const char* a, const char* b) { return std::strcmp(a, b); }

int main() {
    using namespace GameCore;
    auto close = symbol<void (*)(lua_State*)>("lua_close");
    std::unique_ptr<lua_State, decltype(close)> state(symbol<lua_State* (*)()>("luaL_newstate")(), close);
    auto* L = state.get();
    check(L != nullptr, "new Lua state");
    Player::CityID from(PlayerTypes(9), 17), to(PlayerTypes(8), 19);
    lua_pushnil(L);
    for (int n : {1, -2, 3, 42}) lua_pushinteger(L, n);
    check(!GameCore::Lua::GetOriginAndDestination(L, 2, from, to) &&
          from.GetID() == 17 && to.GetID() == 19, "four city fields alone are rejected");
    lua_pushnil(L);
    check(GameCore::Lua::GetOriginAndDestination(L, 2, from, to) &&
          from.GetPlayer() == PlayerTypes(1) && from.GetID() == 0xfffffffeu &&
          to.GetPlayer() == PlayerTypes(3) && to.GetID() == 42 &&
          from.GetType() == Player::ComponentID::CITY && to.GetType() == Player::ComponentID::CITY &&
          lua_gettop(L) == 6, "endpoint order, width and component type");

    using Plot = GameCore::Lua::IMapPlot;
    int index = 91, next = -1;
    check(!Plot::GetPlotIndex(L, &index, 2, 0, &next) && next == 2 && index == 91,
          "excess plot arguments");
    check(Plot::GetPlotIndex(L, &index, 3, 3, &next) && next == 4 && index == -2 &&
          lua_gettop(L) == 6, "single plot index with trailing arguments");
    const Map::Plot::Instance* plot = nullptr;
    check(!Plot::GetPlotInstance(L, &plot, 3, 4, &next) && next == 3, "no plot argument");

    struct Techs : GameCore::Lua::IPlayerTechs { using IPlayerTechs::lResearchQueueAux; };
    struct Religion : GameCore::Lua::IGameReligion { using IGameReligion::lGetReligions; };
    auto pushClosure = symbol<void (*)(lua_State*, lua_CFunction, int)>("lua_pushcclosure");
    auto call = symbol<int (*)(lua_State*, int, int, int)>("lua_pcall");
    for (auto binding : {Techs::lResearchQueueAux, Religion::lGetReligions}) {
        lua_settop(L, 0);
        pushClosure(L, binding, 0);
        lua_pushnil(L);
        check(call(L, 1, 0, 0) != 0 && lua_gettop(L) == 1 &&
              std::strstr(lua_tostring(L, 1), "Not a valid instance"), "reject a nil receiver");
    }
}
