#pragma once

#include "GameCore/Lua/API.hpp"
#include "XP2/Types.hpp"

namespace c6::fractal { struct Instance; }

namespace GameCore::Lua {

class IFractal {
public:
    static void Register(lua_State* L);
protected:
    static int pRegister(lua_State* L);
    static int32_t lCreate(lua_State* L);
    static int32_t lCreateRifts(lua_State* L);
    static int32_t lBuildRidges(lua_State* L);
    static c6::fractal::Instance* CreateFractal(lua_State* L);
    static int32_t lGetHeight(lua_State* L);
    static int32_t lDestroy(lua_State* L);
private:
    static c6::fractal::Instance* fractalAt(lua_State* L, int index);
    static int initializeFractal(lua_State* L, bool withRifts);
};

} // namespace GameCore::Lua
