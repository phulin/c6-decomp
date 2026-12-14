#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/StaticVirtualInstance.hpp"

namespace GameCore::Cache::Lua {

class IDiplomacyManager : public GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IDiplomacyManager, GameCore::Cache::Diplomacy::Manager> {
public:
    // XP2 declaration 0x2780890
    static void Register(lua_State * L);
    // XP2 declaration 0x2780900
    static GameCore::Cache::Diplomacy::Manager * GetInstance(lua_State *, int);
    // XP2 declaration 0x2780910
    virtual void RegisterMembers(lua_State * L);
protected:
    // XP2 declaration 0x2780a60
    static int32_t lGetKeyName(lua_State * L);
    // XP2 declaration 0x2780a90
    static int32_t lFindTextKey(lua_State * L);
    // XP2 declaration 0x2780b90
    static int32_t lFindReasonTextKey(lua_State * L);
    // XP2 declaration 0x2780ca0
    static int32_t lFindReasonAgendaTextKey(lua_State * L);
    // XP2 declaration 0x2780db0
    static int32_t lRequestSession(lua_State * L);
    // XP2 declaration 0x2780e40
    static int32_t lAddCommand(lua_State * L);
    // XP2 declaration 0x2780eb0
    static int32_t lAddResponse(lua_State * L);
    // XP2 declaration 0x2780f40
    static int32_t lAddStatement(lua_State * L);
    // XP2 declaration 0x2780fd0
    static int32_t lCloseSession(lua_State * L);
    // XP2 declaration 0x2781000
    static int32_t lSendAction(lua_State * L);
    // XP2 declaration 0x27810e0
    static int32_t lTestAction(lua_State * L);
    // XP2 declaration 0x2781220
    static int32_t lFindOpenSessionID(lua_State * L);
    // XP2 declaration 0x2781280
    static int32_t lGetSessionInfo(lua_State * L);
    // XP2 declaration 0x2781380
    static int32_t lHasQueuedSession(lua_State * L);
    // XP2 declaration 0x27813b0
    static int32_t lIsSessionIDOpen(lua_State * L);
public:
    // XP2 declaration 0x2781400
    IDiplomacyManager();
    // Linux XP2 RVA 0x2781580
    static const char* GetInstanceName() { return "DiplomacyManager"; }
};

} // namespace GameCore::Cache::Lua
