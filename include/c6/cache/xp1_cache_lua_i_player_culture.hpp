#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::Lua::XP1::IPlayerCulture
namespace GameCore::Cache::Lua::XP1 {
class IPlayerCulture : public GameCore::Cache::Lua::IPlayerCulture {
public:
    // XP2 declaration 0x280f220
    IPlayerCulture();
    // XP2 declaration 0x280f170
    static void Register(lua_State * L);
    // XP2 declaration 0x280f1e0
    virtual void PushMethods(lua_State * L, int t);  // virtual slot 0
protected:
    // XP2 declaration 0x280f240
    static int32 lGetPolicyToUnlock(lua_State * L);
};
}
#endif // XP2 scaffold
