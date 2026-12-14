#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Cache/Lua/ICityBuildQueue.hpp"

namespace xp2::GameCore::Cache::Lua::XP2 {

class ICityBuildQueue : public GameCore::Cache::Lua::ICityBuildQueue {
public:
    // XP2 declaration 0x280fad0
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x280fb40
    // DWARF: virtual void PushMethods(lua_State * L, int t);
    virtual void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x280fb80
    // DWARF: static int32 lGetUnitResourceCost(lua_State * L);
    static int32_t lGetUnitResourceCost(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x280fbe0
    ICityBuildQueue();
};

} // namespace xp2::GameCore::Cache::Lua::XP2
