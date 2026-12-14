#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/StaticVirtualInstance.hpp"

namespace xp2::GameCore::Cache::Lua {

class IDiplomacyManager : public GameCore::Lua::StaticVirtualInstance<xp2::Type<"GameCore::Cache::Lua::IDiplomacyManager, GameCore::Cache::Diplomacy::Manager">> {
public:
    // XP2 declaration 0x2780890
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2780900
    // DWARF: static GameCore::Cache::Diplomacy::Manager * GetInstance(lua_State *, int);
    static GameCore::Cache::Diplomacy::Manager * GetInstance(xp2::Type<"lua_State"> *, int);
    // XP2 declaration 0x2780910
    // DWARF: virtual void RegisterMembers(lua_State * L);
    virtual void RegisterMembers(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x2780a60
    // DWARF: static int32 lGetKeyName(lua_State * L);
    static int32_t lGetKeyName(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2780a90
    // DWARF: static int32 lFindTextKey(lua_State * L);
    static int32_t lFindTextKey(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2780b90
    // DWARF: static int32 lFindReasonTextKey(lua_State * L);
    static int32_t lFindReasonTextKey(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2780ca0
    // DWARF: static int32 lFindReasonAgendaTextKey(lua_State * L);
    static int32_t lFindReasonAgendaTextKey(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2780db0
    // DWARF: static int32 lRequestSession(lua_State * L);
    static int32_t lRequestSession(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2780e40
    // DWARF: static int32 lAddCommand(lua_State * L);
    static int32_t lAddCommand(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2780eb0
    // DWARF: static int32 lAddResponse(lua_State * L);
    static int32_t lAddResponse(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2780f40
    // DWARF: static int32 lAddStatement(lua_State * L);
    static int32_t lAddStatement(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2780fd0
    // DWARF: static int32 lCloseSession(lua_State * L);
    static int32_t lCloseSession(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2781000
    // DWARF: static int32 lSendAction(lua_State * L);
    static int32_t lSendAction(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27810e0
    // DWARF: static int32 lTestAction(lua_State * L);
    static int32_t lTestAction(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2781220
    // DWARF: static int32 lFindOpenSessionID(lua_State * L);
    static int32_t lFindOpenSessionID(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2781280
    // DWARF: static int32 lGetSessionInfo(lua_State * L);
    static int32_t lGetSessionInfo(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2781380
    // DWARF: static int32 lHasQueuedSession(lua_State * L);
    static int32_t lHasQueuedSession(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27813b0
    // DWARF: static int32 lIsSessionIDOpen(lua_State * L);
    static int32_t lIsSessionIDOpen(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2781400
    IDiplomacyManager();
    // XP2 declaration 0x2781580
    static const char * GetInstanceName();
};

} // namespace xp2::GameCore::Cache::Lua
