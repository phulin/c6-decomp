#pragma once

#if 0 // XP2 scaffold
// GameCore::Lua::IPlayerResources
namespace GameCore::Lua {
class IPlayerResources : public GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerResources, GameCore::Player::Resources> {
public:
    // XP2 declaration 0x2cdc4a0
    IPlayerResources();
    // XP2 declaration 0x2cdc2e0
    static void Register(lua_State * L);
    // XP2 declaration 0x2cdc360
    virtual void PushMethods(lua_State * L, int t);  // virtual slot 0
    // XP2 declaration 0x2cdc350
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x2cd62a0
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x2cdc3d0
    static int32 lGetResourceAmount(lua_State * L);
    // XP2 declaration 0x2cdc430
    static int32 lHasResource(lua_State * L);
};
}
#endif // XP2 scaffold
