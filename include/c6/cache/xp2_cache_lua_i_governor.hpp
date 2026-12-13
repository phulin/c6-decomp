#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::Lua::XP2::IGovernor
namespace GameCore::Cache::Lua::XP2 {
class IGovernor : public GameCore::Cache::Lua::IGovernor {
public:
    // XP2 declaration 0x2813020
    IGovernor();
    // XP2 declaration 0x2812f70
    static void Register(lua_State * L);
    // XP2 declaration 0x2812fe0
    virtual void PushMethods(lua_State * L, int t);  // virtual slot 0
protected:
    // XP2 declaration 0x2813040
    static int32 lCanAssignToMajorCiv(lua_State * L);
};
}
#endif // XP2 scaffold
