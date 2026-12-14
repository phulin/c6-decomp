#include "GameCore/Lua/IFractal.hpp"
#include "GameCore/Lua/ScriptMap.hpp"
#include "GameCore/Lua/Functions.hpp"
#include "GameCore/Fractal/Instance.hpp"

#include <memory>

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cb1cd0
void IFractal::Register(lua_State* L) {
    GameCore::Lua::detail::registerProtected(L, pRegister);
}

// Linux XP2 RVA 0x2cb1ce0
int IFractal::pRegister(lua_State* L) {
    GameCore::Lua::detail::pushGlobalTable(L, "Fractal", 3);
    GameCore::Lua::detail::setMethod(L, -2, "Create", lCreate);
    GameCore::Lua::detail::setMethod(L, -2, "CreateRifts", lCreateRifts);
    return 0;
}

GameCore::Fractal::Instance* IFractal::fractalAt(lua_State* L, int index) {
    using Fractal = GameCore::Fractal::Instance;
    luaL_checktype(L, index, detail::userdata);
    if (lua_objlen(L, index) == sizeof(Fractal) && lua_getmetatable(L, index)) {
        lua_getfield(L, -1, "__gc");
        const bool match = lua_tocfunction(L, -1) == lDestroy;
        lua_settop(L, -3);
        if (match) return static_cast<Fractal*>(lua_touserdata(L, index));
    }
    luaL_error(L, "Invalid fractal.");
    return nullptr;
}

int IFractal::initializeFractal(lua_State* L, bool withRifts) {
    auto* result = CreateFractal(L);
    const int width = int(lua_tointeger(L, 1));
    const int height = int(lua_tointeger(L, 2));
    const int grain = int(lua_tointeger(L, 3));
    auto& random = ScriptMapBindings::Get(L).map.world.GetTerrainBuilder().GetRandom();
    const int flags = GetFractalFlags(L, 4);
    GameCore::Fractal::Instance* rift = nullptr;
    int x, y;
    if (withRifts) {
        if (lua_touserdata(L, 5)) rift = fractalAt(L, 5);
        x = int(luaL_optinteger(L, 6, 7));
        y = int(luaL_optinteger(L, 7, 6));
    } else {
        // Create checks nil specifically, after pushing the new userdata.
        x = lua_type(L, 5) == detail::nil ? 7 : int(lua_tointeger(L, 5));
        y = lua_type(L, 6) == detail::nil ? 6 : int(lua_tointeger(L, 6));
    }
    try {
        result->Initialize(width, height, grain, random, flags, rift, x, y);
        return 1;
    } catch (const std::logic_error&) {
        // The simulator bounds the lattice and rift accesses.
    }
    return luaL_error(L, "Invalid fractal dimensions.");
}

// Linux XP2 RVA 0x2cb1da0
int32_t IFractal::lCreate(lua_State* L) {
    return initializeFractal(L, false);
}

// Linux XP2 RVA 0x2cb1ea0
int32_t IFractal::lCreateRifts(lua_State* L) {
    return initializeFractal(L, true);
}

// Linux XP2 RVA 0x2cb1f90
int32_t IFractal::lBuildRidges(lua_State* L) {
    auto* fractal = fractalAt(L, 1);
    auto& random = ScriptMapBindings::Get(L).map.world.GetTerrainBuilder().GetRandom();
    const int count = int(lua_tointeger(L, 2));
    const int flags = GetFractalFlags(L, 3);
    const int ridgeWeight = int(lua_tointeger(L, 4));
    const int fractalWeight = int(lua_tointeger(L, 5));
    try {
        fractal->RidgeBuilder(random, count, flags, ridgeWeight, fractalWeight);
        return 0;
    } catch (const std::domain_error&) {
        // Reject a saturated lattice after the builder's last retry.
    }
    return luaL_error(L, "No separated ridge seed available.");
}

// Linux XP2 RVA 0x2cb2130
GameCore::Fractal::Instance* IFractal::CreateFractal(lua_State* L) {
    using Fractal = GameCore::Fractal::Instance;
    auto* value = std::construct_at(static_cast<Fractal*>(lua_newuserdata(L, sizeof(Fractal))));
    lua_createtable(L, 0, 0);
    lua_createtable(L, 0, 0);
    lua_pushvalue(L, -3);
    detail::setMethod(L, -2, "GetHeight", lGetHeight, 1);
    lua_pushvalue(L, -3);
    detail::setMethod(L, -2, "BuildRidges", lBuildRidges, 1);
    lua_setfield(L, -2, "__index");
    detail::setMethod(L, -2, "__gc", lDestroy);
    lua_setmetatable(L, -2);
    return value;
}

// Linux XP2 RVA 0x2cb2240
int32_t IFractal::lGetHeight(lua_State* L) {
    auto* fractal = fractalAt(L, 1);
    if (lua_gettop(L) == 2) {
        lua_pushinteger(L, fractal->GetHeightFromPercent(int(lua_tointeger(L, 2))));
    } else if (lua_gettop(L) == 3) {
        const int x = int(lua_tointeger(L, 2));
        const int y = int(lua_tointeger(L, 3));
        lua_pushinteger(L, fractal->GetHeight(x, y));
    } else {
        return luaL_error(L, "Invalid number of arguments.");
    }
    return 1;
}

// Linux XP2 RVA 0x2cb22e0
int32_t IFractal::lDestroy(lua_State* L) {
    std::destroy_at(fractalAt(L, 1));
    lua_pushnil(L);
    lua_setmetatable(L, 1);
    return 0;
}

} // namespace GameCore::Lua
