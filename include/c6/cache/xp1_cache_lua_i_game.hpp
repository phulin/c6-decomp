#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::Lua::XP1::IGame
namespace GameCore::Cache::Lua::XP1 {
class IGame : public GameCore::Cache::Lua::IGame {
public:
    // XP2 declaration 0x280e070
    IGame();
    // XP2 declaration 0x280def0
    static void Register(lua_State * L);
    // XP2 declaration 0x280df60
    virtual void RegisterMembers(lua_State * L);  // virtual slot 0
protected:
    // XP2 declaration 0x280dfb0
    static int32 lGetHistoryManager(lua_State * L);
    // XP2 declaration 0x280dff0
    static int32 lGetEras(lua_State * L);
    // XP2 declaration 0x280e030
    static int32 lGetEmergencyManager(lua_State * L);
};
}
#endif // XP2 scaffold
