#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedVirtualInstance.hpp"

namespace xp2::GameCore::Cache::Lua {

class IPlayerUnits : public GameCore::Lua::ScopedVirtualInstance<xp2::Type<"GameCore::Cache::Lua::IPlayerUnits, GameCore::Cache::Player::Units">> {
public:
    // XP2 declaration 0x279e9c0
    static const char * GetTypeName();
    // XP2 declaration 0x27a98e0
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a9950
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a9960
    // DWARF: virtual void PushMethods(lua_State * L, int t);
    virtual void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x27a9aa0
    // DWARF: static int32 lMembersAux(lua_State * L);
    static int32_t lMembersAux(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a9b30
    // DWARF: static int32 lMembers(lua_State * L);
    static int32_t lMembers(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a9b60
    // DWARF: static int32 lGetCount(lua_State * L);
    static int32_t lGetCount(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a9ba0
    // DWARF: static int32 lFindID(lua_State * L);
    static int32_t lFindID(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a9bf0
    // DWARF: static int32 lGetFirstReadyUnit(lua_State * L);
    static int32_t lGetFirstReadyUnit(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a9c20
    // DWARF: static int32 lGetNextExtractingArchaeologist(lua_State * L);
    static int32_t lGetNextExtractingArchaeologist(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a9c50
    // DWARF: static int32 lGetProcessingState(lua_State * L);
    static int32_t lGetProcessingState(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x27a9d80
    IPlayerUnits();
};

} // namespace xp2::GameCore::Cache::Lua
