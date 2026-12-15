#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Lua/ScopedInstance.hpp"

namespace GameCore::Lua {

class IFreeCities : public GameCore::Lua::ScopedInstance<GameCore::Lua::IFreeCities, GameCore::FreeCities::Instance> {
public:
    static void PushMethods(lua_State * L, int t);
protected:
    static int32_t lGetLocation(lua_State * L);
    static int32_t lGetPlot(lua_State * L);
public:
    static void HandleMissingInstance(lua_State* L);
protected:
    static int32_t lGetIndex(lua_State * L);
    static int32_t lGetX(lua_State * L);
    static int32_t lGetY(lua_State * L);
    static int32_t lGetUrbanDefenses(lua_State * L);
public:
    static const char* GetTypeName();
};

} // namespace GameCore::Lua
