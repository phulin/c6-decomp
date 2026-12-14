#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/ScopedInstance.hpp"

namespace GameCore::Lua {

class INotificationInstance : public GameCore::Lua::ScopedInstance<GameCore::Lua::INotificationInstance, GameCore::Reporting::Notification::Instance> {
public:
    // XP2 declaration 0x2ccf790
    static void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x2ccfc70
    static int32_t lGetID(lua_State * L);
    // XP2 declaration 0x2ccfcc0
    static int32_t lGetLocation(lua_State * L);
    // XP2 declaration 0x2ccfd10
    static int32_t lGetMessage(lua_State * L);
    // XP2 declaration 0x2ccfd50
    static int32_t lGetSummary(lua_State * L);
    // XP2 declaration 0x2ccfd90
    static int32_t lGetTarget(lua_State * L);
    // XP2 declaration 0x2ccfe10
    static int32_t lGetTypeName(lua_State * L);
    // XP2 declaration 0x2ccfe70
    static int32_t lActivate(lua_State * L);
    // XP2 declaration 0x2ccfed0
    static int32_t lGetValue(lua_State * L);
    // XP2 declaration 0x2ccff90
    static int32_t lGetIconName(lua_State * L);
public:
    // Linux XP2 RVA 0x2cd00c0
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
protected:
    // XP2 declaration 0x2cd00d0
    static int32_t lAutoExpires(lua_State * L);
    // XP2 declaration 0x2cd00e0
    static int32_t lCanUserDismiss(lua_State * L);
    // XP2 declaration 0x2cd00f0
    static int32_t lGetAddedTurn(lua_State * L);
    // XP2 declaration 0x2cd0100
    static int32_t lGetCount(lua_State * L);
    // XP2 declaration 0x2cd0110
    static int32_t lGetEndTurnBlocking(lua_State * L);
    // XP2 declaration 0x2cd0120
    static int32_t lGetExpireTurn(lua_State * L);
    // XP2 declaration 0x2cd0130
    static int32_t lGetGroup(lua_State * L);
    // XP2 declaration 0x2cd0140
    static int32_t lGetPlayerID(lua_State * L);
    // XP2 declaration 0x2cd0150
    static int32_t lGetSeverity(lua_State * L);
    // XP2 declaration 0x2cd0160
    static int32_t lGetType(lua_State * L);
    // XP2 declaration 0x2cd0170
    static int32_t lIsAutoNotify(lua_State * L);
    // XP2 declaration 0x2cd0180
    static int32_t lIsDismissed(lua_State * L);
    // XP2 declaration 0x2cd0190
    static int32_t lIsExpired(lua_State * L);
    // XP2 declaration 0x2cd01a0
    static int32_t lIsLocationValid(lua_State * L);
    // XP2 declaration 0x2cd01b0
    static int32_t lIsNeeded(lua_State * L);
    // XP2 declaration 0x2cd01c0
    static int32_t lIsTargetValid(lua_State * L);
    // XP2 declaration 0x2cd01d0
    static int32_t lIsValidForPhase(lua_State * L);
    // XP2 declaration 0x2cd01e0
    static int32_t lIsVisibleInUI(lua_State * L);
    // XP2 declaration 0x2cd01f0
    static int32_t lIsIconDisplayable(lua_State * L);
public:
    // Linux XP2 RVA 0x2cd0670
    static const char* GetTypeName() { return "NotificationInstance"; }
};

} // namespace GameCore::Lua
