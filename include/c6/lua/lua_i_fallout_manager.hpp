#pragma once

#if 0 // XP2 scaffold
// GameCore::Lua::IGameFalloutManager
namespace GameCore::Lua {
class IGameFalloutManager : public GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IGameFalloutManager, GameCore::Game::Fallout::Manager> {
public:
    // XP2 declaration 0x2cb1b30
    IGameFalloutManager();
    // XP2 declaration 0x2cb15d0
    static void Register(lua_State * L);
    // XP2 declaration 0x2cb1650
    virtual void PushMethods(lua_State * L, int t);  // virtual slot 0
    // XP2 declaration 0x2cb1640
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x2cb1cc0
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x2cb17f0
    static int32 lAddFallout(lua_State * L);
    // XP2 declaration 0x2cb1860
    static int32 lRemoveFallout(lua_State * L);
    // XP2 declaration 0x2cb18b0
    static int32 lGetFalloutTurnsRemaining(lua_State * L);
    // XP2 declaration 0x2cb1920
    static int32 lSetFalloutTurnsRemaining(lua_State * L);
    // XP2 declaration 0x2cb1990
    static int32 lGetFalloutPreventsWork(lua_State * L);
    // XP2 declaration 0x2cb19f0
    static int32 lSetFalloutPreventsWork(lua_State * L);
    // XP2 declaration 0x2cb1a60
    static int32 lHasFallout(lua_State * L);
    // XP2 declaration 0x2cb1ac0
    static int32 lGetFalloutDamageOverride(lua_State * L);
    // XP2 declaration 0x2cb1af0
    static int32 lSetFalloutDamageOverride(lua_State * L);
};
}
#endif // XP2 scaffold
