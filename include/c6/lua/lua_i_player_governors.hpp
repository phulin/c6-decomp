#pragma once

#if 0 // XP2 scaffold
// GameCore::Lua::IPlayerGovernors
namespace GameCore::Lua {
class IPlayerGovernors : public GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerGovernors, GameCore::Player::Governors> {
public:
    // XP2 declaration 0x2cd9eb0
    IPlayerGovernors();
    // XP2 declaration 0x2cd9d90
    static void Register(lua_State * L);
    // XP2 declaration 0x2cd9e10
    virtual void PushMethods(lua_State * L, int t);  // virtual slot 0
    // XP2 declaration 0x2cd9e00
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x2cda050
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x2cd9ed0
    static int32 lGetGovernorPoints(lua_State * L);
    // XP2 declaration 0x2cd9ee0
    static int32 lChangeGovernorPoints(lua_State * L);
    // XP2 declaration 0x2cd9ef0
    static int32 lGetGovernorPointsSpent(lua_State * L);
};
}
#endif // XP2 scaffold
