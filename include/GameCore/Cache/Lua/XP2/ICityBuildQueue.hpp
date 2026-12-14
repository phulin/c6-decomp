#pragma once

#include "xp2/types.hpp"
#include "GameCore/Cache/Lua/ICityBuildQueue.hpp"

namespace GameCore::Cache::Lua::XP2 {

class ICityBuildQueue : public GameCore::Cache::Lua::ICityBuildQueue {
public:
    static void Register(lua_State * L);
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x280fb80
    static int32_t lGetUnitResourceCost(lua_State * L);
public:
    ICityBuildQueue();
};

} // namespace GameCore::Cache::Lua::XP2
