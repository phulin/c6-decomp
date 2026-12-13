#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::Lua::XP2::ICityBuildQueue
namespace GameCore::Cache::Lua::XP2 {
class ICityBuildQueue : public GameCore::Cache::Lua::ICityBuildQueue {
public:
    // XP2 declaration 0x280fbe0
    ICityBuildQueue();
    // XP2 declaration 0x280fad0
    static void Register(lua_State * L);
    // XP2 declaration 0x280fb40
    virtual void PushMethods(lua_State * L, int t);  // virtual slot 0
protected:
    // XP2 declaration 0x280fb80
    static int32 lGetUnitResourceCost(lua_State * L);
};
}
#endif // XP2 scaffold
