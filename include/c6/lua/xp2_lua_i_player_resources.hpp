#pragma once

#if 0 // XP2 scaffold
// GameCore::Lua::XP2::IPlayerResources
namespace GameCore::Lua::XP2 {
class IPlayerResources : public GameCore::Lua::IPlayerResources {
public:
    // XP2 declaration 0x2cebaf0
    IPlayerResources();
    // XP2 declaration 0x2ceb9f0
    static void Register(lua_State * L);
    // XP2 declaration 0x2ceba60
    virtual void PushMethods(lua_State * L, int t);  // virtual slot 0
protected:
    // XP2 declaration 0x2cebaa0
    static int32 lChangeResourceAmount(lua_State * L);
};
}
#endif // XP2 scaffold
