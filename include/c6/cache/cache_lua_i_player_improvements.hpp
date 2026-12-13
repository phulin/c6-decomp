#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::Lua::IPlayerImprovements
namespace GameCore::Cache::Lua {
class IPlayerImprovements : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerImprovements, GameCore::Cache::Player::Improvements> {
public:
    // XP2 declaration 0x27a5010
    IPlayerImprovements();
    // XP2 declaration 0x27a4e70
    static void Register(lua_State * L);
    // XP2 declaration 0x27a4ef0
    virtual void PushMethods(lua_State * L, int t);  // virtual slot 0
    // XP2 declaration 0x27a4ee0
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x279e9e0
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x27a4f30
    static int32 lGetImprovementPlots(lua_State * L);
};
}
#endif // XP2 scaffold
