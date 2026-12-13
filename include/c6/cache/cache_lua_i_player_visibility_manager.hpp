#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::Lua::IPlayerVisibilityManager
namespace GameCore::Cache::Lua {
class IPlayerVisibilityManager : public GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IPlayerVisibilityManager, GameCore::Cache::Map::Player::Visibility::Manager> {
public:
    // XP2 declaration 0x27aaa60
    IPlayerVisibilityManager();
    // XP2 declaration 0x27aa920
    static void Register(lua_State * L);
    // XP2 declaration 0x27aab70
    static const char * GetInstanceName();
    // XP2 declaration 0x27aa990
    static GameCore::Cache::Map::Player::Visibility::Manager * GetInstance(lua_State *, int);
    // XP2 declaration 0x27aa9a0
    virtual void RegisterMembers(lua_State * L);  // virtual slot 0
protected:
    // XP2 declaration 0x27aa9e0
    static int32 lGetPlayerVisibility(lua_State * L);
    // XP2 declaration 0x27aaa10
    static int32 lIsVisibleToNonOwner(lua_State * L);
};
}
#endif // XP2 scaffold
