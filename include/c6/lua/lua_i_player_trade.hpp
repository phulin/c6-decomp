#pragma once

#if 0 // XP2 scaffold
// GameCore::Lua::IPlayerTrade
namespace GameCore::Lua {
class IPlayerTrade : public GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade> {
public:
    // XP2 declaration 0x2cdd9e0
    IPlayerTrade();
    // XP2 declaration 0x2cdd8f0
    static void Register(lua_State * L);
    // XP2 declaration 0x2cdd970
    virtual void PushMethods(lua_State * L, int t);  // virtual slot 0
    // XP2 declaration 0x2cdd960
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x2cd6230
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x2cdda00
    static int32 lCountOutgoingRoutes(lua_State * L);
    // XP2 declaration 0x2cdda10
    static int32 lGetOutgoingRouteCapacity(lua_State * L);
};
}
#endif // XP2 scaffold
