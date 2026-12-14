#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/StaticInstance.hpp"

namespace xp2::GameCore::Lua {

class INotificationManager : public GameCore::Lua::StaticInstance<xp2::Type<"GameCore::Lua::INotificationManager, GameCore::Reporting::Notification::Manager">> {
public:
    // XP2 declaration 0x2cd0680
    // DWARF: static GameCore::Reporting::Notification::Manager * GetInstance(lua_State *, int);
    static GameCore::Reporting::Notification::Manager * GetInstance(xp2::Type<"lua_State"> *, int);
    // XP2 declaration 0x2cd0690
    // DWARF: static void RegisterMembers(lua_State * L);
    static void RegisterMembers(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x2cd0760
    // DWARF: static int32 lFind(lua_State * L);
    static int32_t lFind(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd07e0
    // DWARF: static int32 lFindEndTurnBlocking(lua_State * L);
    static int32_t lFindEndTurnBlocking(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd0850
    // DWARF: static int32 lFindType(lua_State * L);
    static int32_t lFindType(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd08c0
    // DWARF: static int32 lDismiss(lua_State * L);
    static int32_t lDismiss(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd09b0
    // DWARF: static int32 lGetAllEndTurnBlocking(lua_State * L);
    static int32_t lGetAllEndTurnBlocking(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd0b20
    // DWARF: static int32 lGetFirstEndTurnBlocking(lua_State * L);
    static int32_t lGetFirstEndTurnBlocking(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd0b60
    // DWARF: static int32 lGetList(lua_State * L);
    static int32_t lGetList(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd0c90
    // DWARF: static int32 lRestoreVisualState(lua_State * L);
    static int32_t lRestoreVisualState(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd0cc0
    // DWARF: static int32 lSendNotification(lua_State * L);
    static int32_t lSendNotification(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2ce98d0
    static const char * GetInstanceName();
};

} // namespace xp2::GameCore::Lua
