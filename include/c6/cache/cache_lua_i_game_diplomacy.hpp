#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::Lua::IGameDiplomacy
namespace GameCore::Cache::Lua {
class IGameDiplomacy : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameDiplomacy, GameCore::Cache::Game::DiplomaticRelations> {
public:
    // XP2 declaration 0x278bb40
    IGameDiplomacy();
    // XP2 declaration 0x278b9f0
    static void Register(lua_State * L);
    // XP2 declaration 0x278ba70
    virtual void PushMethods(lua_State * L, int t);  // virtual slot 0
    // XP2 declaration 0x278ba60
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x278b260
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x278bae0
    static int32 lGetMinPeaceDuration(lua_State * L);
    // XP2 declaration 0x278bb10
    static int32 lGetDenounceTimeLimit(lua_State * L);
};
}
#endif // XP2 scaffold
