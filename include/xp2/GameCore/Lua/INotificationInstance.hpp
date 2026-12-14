#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedInstance.hpp"

namespace xp2::GameCore::Lua {

class INotificationInstance : public GameCore::Lua::ScopedInstance<xp2::Type<"GameCore::Lua::INotificationInstance, GameCore::Reporting::Notification::Instance">> {
public:
    // XP2 declaration 0x2ccf790
    // DWARF: static void PushMethods(lua_State * L, int t);
    static void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x2ccfc70
    // DWARF: static int32 lGetID(lua_State * L);
    static int32_t lGetID(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ccfcc0
    // DWARF: static int32 lGetLocation(lua_State * L);
    static int32_t lGetLocation(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ccfd10
    // DWARF: static int32 lGetMessage(lua_State * L);
    static int32_t lGetMessage(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ccfd50
    // DWARF: static int32 lGetSummary(lua_State * L);
    static int32_t lGetSummary(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ccfd90
    // DWARF: static int32 lGetTarget(lua_State * L);
    static int32_t lGetTarget(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ccfe10
    // DWARF: static int32 lGetTypeName(lua_State * L);
    static int32_t lGetTypeName(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ccfe70
    // DWARF: static int32 lActivate(lua_State * L);
    static int32_t lActivate(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ccfed0
    // DWARF: static int32 lGetValue(lua_State * L);
    static int32_t lGetValue(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ccff90
    // DWARF: static int32 lGetIconName(lua_State * L);
    static int32_t lGetIconName(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2cd00c0
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x2cd00d0
    // DWARF: static int32 lAutoExpires(lua_State * L);
    static int32_t lAutoExpires(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd00e0
    // DWARF: static int32 lCanUserDismiss(lua_State * L);
    static int32_t lCanUserDismiss(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd00f0
    // DWARF: static int32 lGetAddedTurn(lua_State * L);
    static int32_t lGetAddedTurn(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd0100
    // DWARF: static int32 lGetCount(lua_State * L);
    static int32_t lGetCount(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd0110
    // DWARF: static int32 lGetEndTurnBlocking(lua_State * L);
    static int32_t lGetEndTurnBlocking(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd0120
    // DWARF: static int32 lGetExpireTurn(lua_State * L);
    static int32_t lGetExpireTurn(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd0130
    // DWARF: static int32 lGetGroup(lua_State * L);
    static int32_t lGetGroup(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd0140
    // DWARF: static int32 lGetPlayerID(lua_State * L);
    static int32_t lGetPlayerID(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd0150
    // DWARF: static int32 lGetSeverity(lua_State * L);
    static int32_t lGetSeverity(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd0160
    // DWARF: static int32 lGetType(lua_State * L);
    static int32_t lGetType(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd0170
    // DWARF: static int32 lIsAutoNotify(lua_State * L);
    static int32_t lIsAutoNotify(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd0180
    // DWARF: static int32 lIsDismissed(lua_State * L);
    static int32_t lIsDismissed(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd0190
    // DWARF: static int32 lIsExpired(lua_State * L);
    static int32_t lIsExpired(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd01a0
    // DWARF: static int32 lIsLocationValid(lua_State * L);
    static int32_t lIsLocationValid(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd01b0
    // DWARF: static int32 lIsNeeded(lua_State * L);
    static int32_t lIsNeeded(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd01c0
    // DWARF: static int32 lIsTargetValid(lua_State * L);
    static int32_t lIsTargetValid(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd01d0
    // DWARF: static int32 lIsValidForPhase(lua_State * L);
    static int32_t lIsValidForPhase(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd01e0
    // DWARF: static int32 lIsVisibleInUI(lua_State * L);
    static int32_t lIsVisibleInUI(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd01f0
    // DWARF: static int32 lIsIconDisplayable(lua_State * L);
    static int32_t lIsIconDisplayable(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2cd0670
    static const char * GetTypeName();
};

} // namespace xp2::GameCore::Lua
