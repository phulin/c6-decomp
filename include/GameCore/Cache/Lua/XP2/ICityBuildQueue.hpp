#pragma once

#include "xp2/types.hpp"
#include "GameCore/Cache/Lua/ICityBuildQueue.hpp"

namespace GameCore::Cache::Lua::XP2 {

class ICityBuildQueue : public GameCore::Cache::Lua::ICityBuildQueue {
public:
    // XP2 declaration 0x280fad0
    static void Register(lua_State * L);
    // XP2 declaration 0x280fb40
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x280fb80
    static int32_t lGetUnitResourceCost(lua_State * L);
public:
    // XP2 declaration 0x280fbe0
    ICityBuildQueue();
};

} // namespace GameCore::Cache::Lua::XP2
