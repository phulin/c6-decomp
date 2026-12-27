#pragma once

#include "Libraries.hpp"

struct lua_State;

#include "GameCore/Cache/Lua/ICityBuildQueue.hpp"
#include "int32.hpp"

namespace GameCore::Cache::Lua::XP2 {

class ICityBuildQueue : public GameCore::Cache::Lua::ICityBuildQueue {
public:
    // XP2 declaration 0x280fad0
    static void Register(lua_State * L);
    // XP2 declaration 0x280fb40
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x280fb80
    static int32 lGetUnitResourceCost(lua_State * L);
};

} // namespace GameCore::Cache::Lua::XP2
